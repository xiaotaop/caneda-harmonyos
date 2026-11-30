#include <QtWidgets>
#include <QGenericPlugin>

namespace {
QString checkZoom(QMainWindow *window, QJsonObject &record)
{
    if (!window->windowTitle().contains("113007.xsch"))
        return "Open the D7 simulator copy 113007.xsch";
    QGraphicsView *canvas = nullptr;
    for (auto *view : window->findChildren<QGraphicsView *>())
        if (view->isVisible() && view->inherits("Caneda::GraphicsView"))
            canvas = view;
    if (!canvas || !canvas->scene() || canvas->scene()->items().isEmpty())
        return "No active schematic canvas";

    QAction *zoomIn = nullptr;
    QAction *zoomOut = nullptr;
    for (QAction *item : window->menuBar()->actions()) {
        if (!item->menu() || item->text().remove('&') != "View")
            continue;
        for (QAction *action : item->menu()->actions()) {
            if (action->objectName() == "zoomIn") zoomIn = action;
            if (action->objectName() == "zoomOut") zoomOut = action;
        }
    }
    if (!zoomIn || !zoomOut || !zoomIn->isEnabled() || !zoomOut->isEnabled())
        return "Zoom menu actions unavailable";

    const QTransform before = canvas->transform();
    zoomIn->trigger();
    const QTransform enlarged = canvas->transform();
    zoomOut->trigger();
    const QTransform restored = canvas->transform();
    record["scaleX"] = QJsonArray{before.m11(), enlarged.m11(), restored.m11()};
    record["scaleY"] = QJsonArray{before.m22(), enlarged.m22(), restored.m22()};
    if (enlarged.m11() <= before.m11() || enlarged.m22() <= before.m22())
        return "Zoom in did not enlarge both axes";
    if (!qFuzzyCompare(before.m11(), restored.m11()) || !qFuzzyCompare(before.m22(), restored.m22()))
        return "Zoom out did not restore both axes";
    return {};
}
}

class ZoomProbe : public QGenericPlugin {
    Q_OBJECT
    Q_PLUGIN_METADATA(IID QGenericPluginFactoryInterface_iid FILE "probe.json")
public:
    QObject *create(const QString &key, const QString &) override {
        const QString output = qEnvironmentVariable("CANEDA_D7_OUTPUT");
        if (key != "caneda_d7" || output.isEmpty())
            return nullptr;
        QSettings::setDefaultFormat(QSettings::IniFormat);
        QSettings::setPath(QSettings::IniFormat, QSettings::UserScope, QDir(output).filePath("settings"));
        auto *session = new QObject;
        QTimer::singleShot(1000, session, [output] {
            QJsonObject record{{"platform", QGuiApplication::platformName()}, {"qt", qVersion()}};
            QString error = "No visible main window";
            for (auto *widget : qApp->topLevelWidgets()) {
                auto *window = qobject_cast<QMainWindow *>(widget);
                if (window && window->isVisible()) {
                    error = checkZoom(window, record);
                    break;
                }
            }
            record["error"] = error;
            QFile file(QDir(output).filePath("zoom.json"));
            const QByteArray bytes = QJsonDocument(record).toJson();
            const bool saved = file.open(QIODevice::WriteOnly) && file.write(bytes) == bytes.size() && file.flush();
            qApp->exit(saved && error.isEmpty() ? 0 : 1);
        });
        return session;
    }
};
#include "probe.moc"
