#include <QtWidgets>
#include <QGenericPlugin>
#include <QTest>

namespace {
QString checkMissingBackend(QMainWindow *window, QDir output, QJsonObject &record)
{
    const QString title = window->windowTitle();
    if (!title.contains("rc-lowpass.xsch"))
        return "Open the RC schematic before running the probe";
    if (!QStandardPaths::findExecutable("ngspice").isEmpty())
        return "This case requires ngspice to be absent from PATH";
    QMenu *tools = nullptr;
    for (QAction *item : window->menuBar()->actions())
        if (item->text().remove('&') == "Tools")
            tools = item->menu();
    if (!tools)
        return "Tools menu missing";

    QJsonObject shortcuts;
    QAction *simulate = nullptr;
    for (QAction *action : tools->actions()) {
        const QString name = action->objectName();
        if (name == "simulate" || name == "openSimulation" ||
            name == "openLog" || name == "openNetlist") {
            shortcuts[name] = action->shortcut().toString(QKeySequence::PortableText);
            if (name == "simulate")
                simulate = action;
        }
    }
    record["toolsShortcuts"] = shortcuts;
    if (shortcuts.size() != 4 || !simulate || !simulate->isEnabled())
        return "Simulation actions missing or Simulate disabled";
    QToolButton *button = nullptr;
    for (auto *bar : window->findChildren<QToolBar *>()) {
        auto *candidate = qobject_cast<QToolButton *>(bar->widgetForAction(simulate));
        if (candidate && candidate->isVisible() && candidate->isEnabled())
            button = candidate;
    }
    if (!button)
        return "Simulate toolbar button unavailable";
    QTest::mouseClick(button, Qt::LeftButton);
    QElapsedTimer timeout;
    timeout.start();
    while (timeout.elapsed() < 3000) {
        for (QLabel *label : window->findChildren<QLabel *>()) {
            if (!label->isVisible() || label->text() != "Missing simulator backend...")
                continue;
            record["message"] = label->text();
            record["titleAfter"] = window->windowTitle();
            if (window->windowTitle() != title)
                return "The active document changed on failure";
            if (!window->grab().save(output.filePath("missing-backend.png")))
                return "Could not save the failure screenshot";
            return {};
        }
        QTest::qWait(50);
    }
    return "Missing-backend message not displayed";
}
}

class SimulationEntryProbe : public QGenericPlugin {
    Q_OBJECT
    Q_PLUGIN_METADATA(IID QGenericPluginFactoryInterface_iid FILE "probe.json")
public:
    QObject *create(const QString &key, const QString &) override {
        const QString path = qEnvironmentVariable("CANEDA_D6_OUTPUT");
        if (key != "caneda_d6" || path.isEmpty())
            return nullptr;
        QSettings::setDefaultFormat(QSettings::IniFormat);
        QSettings::setPath(QSettings::IniFormat, QSettings::UserScope, QDir(path).filePath("settings"));
        auto *session = new QObject;
        QTimer::singleShot(1000, session, [path] {
            QJsonObject record{{"qt", qVersion()}, {"platform", QGuiApplication::platformName()}};
            QString error = "No visible Caneda main window";
            for (auto *widget : qApp->topLevelWidgets()) {
                auto *window = qobject_cast<QMainWindow *>(widget);
                if (window && window->isVisible()) {
                    error = checkMissingBackend(window, QDir(path), record);
                    break;
                }
            }
            record["error"] = error;
            QFile log(QDir(path).filePath("entry.json"));
            const QByteArray data = QJsonDocument(record).toJson();
            const bool saved = log.open(QIODevice::WriteOnly) && log.write(data) == data.size() && log.flush();
            qApp->exit(saved && error.isEmpty() ? 0 : 1);
        });
        return session;
    }
};

#include "probe.moc"
