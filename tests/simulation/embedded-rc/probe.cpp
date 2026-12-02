#include <QAction>
#include <QApplication>
#include <QDir>
#include <QGenericPlugin>
#include <QMainWindow>
#include <QMenuBar>
#include <QMenu>
#include <QTabWidget>
#include <QTest>
#include <QTimer>

namespace
{
    bool selectTab(QTabWidget *tabs, const QString &name)
    {
        for(int i = 0; i < tabs->count(); ++i) {
            if(tabs->tabText(i).contains(name)) {
                tabs->setCurrentIndex(i);
                return true;
            }
        }
        return false;
    }

    bool testRun(QTabWidget *tabs, QAction *simulate, const QDir &root,
                 const QString &name, const QByteArray &resistance, bool succeeds)
    {
        if(!selectTab(tabs, name)) {
            return false;
        }
        const QStringList before = root.entryList({"run-*"}, QDir::Dirs);
        simulate->trigger();
        for(int wait = 0; wait < 200; ++wait) {
            QTest::qWait(25);
            for(const QString &entry : root.entryList({"run-*"}, QDir::Dirs)) {
                if(before.contains(entry)) {
                    continue;
                }
                const QDir run(root.filePath(entry));
                QFile log(run.filePath("simulation.log"));
                QFile netlist(run.filePath("input.net"));
                if(!log.open(QIODevice::ReadOnly) || log.size() == 0) {
                    continue;
                }
                if(!netlist.open(QIODevice::ReadOnly)) {
                    return false;
                }
                const QByteArray deck = netlist.readAll();
                if(!deck.contains("\nRR1 in out " + resistance) || !deck.endsWith(".end\n") ||
                   QFileInfo::exists(run.filePath("result.raw")) != succeeds) {
                    qWarning().noquote() << name << "unexpected exported deck or result" << entry;
                    return false;
                }
                int notices = 0;
                for(auto *widget : tabs->currentWidget()->findChildren<QWidget *>()) {
                    if(widget->inherits("Caneda::MessageWidget") && widget->isVisible()) {
                        ++notices;
                    }
                }
                if(notices == 0) {
                    continue; // The worker can finish before the status widget is shown.
                }
                if(notices != 1) {
                    qWarning() << "Overlapping simulation status messages" << name;
                    return false;
                }
                qInfo().noquote() << name << entry;
                return true;
            }
        }
        return false;
    }

    bool runTests(const QDir &root)
    {
        for(QWidget *widget : QApplication::topLevelWidgets()) {
            auto *window = qobject_cast<QMainWindow *>(widget);
            if(!window || !window->isVisible()) {
                continue;
            }
            QTabWidget *tabs = nullptr;
            for(auto *candidate : window->findChildren<QTabWidget *>()) {
                if(candidate->inherits("Caneda::TabWidget")) {
                    tabs = candidate;
                    break;
                }
            }
            QAction *simulate = nullptr;
            QAction *openSimulation = nullptr;
            for(auto *menu : window->menuBar()->actions()) {
                if(menu->menu() && menu->text().remove('&') == "Tools") {
                    for(auto *action : menu->menu()->actions()) {
                        if(action->objectName() == "simulate") {
                            simulate = action;
                        } else if(action->objectName() == "openSimulation") {
                            openSimulation = action;
                        }
                    }
                }
            }
            if(!tabs || !simulate || !openSimulation ||
               !testRun(tabs, simulate, root, "rc-original.xsch", "1k", true) ||
               !testRun(tabs, simulate, root, "rc-invalid.xsch", "invalid", false) ||
               !testRun(tabs, simulate, root, "rc-edited.xsch", "2k", true) ||
               !testRun(tabs, simulate, root, "rc-original.xsch", "1k", true)) {
                return false;
            }
            const int before = tabs->count();
            selectTab(tabs, "rc-invalid.xsch");
            openSimulation->trigger();
            if(tabs->count() != before) {
                return false;
            }
            selectTab(tabs, "rc-original.xsch");
            for(int wait = 0; wait < 20 && tabs->count() == before; ++wait) {
                openSimulation->trigger();
                QTest::qWait(25);
            }
            if(tabs->count() == before + 1) {
                qInfo() << "Open Simulation loaded the successful RAW only";
            }
            return tabs->count() == before + 1 &&
                   tabs->tabText(tabs->currentIndex()).contains("result.raw");
        }
        return false;
    }
}

class EmbeddedRcProbe : public QGenericPlugin
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID QGenericPluginFactoryInterface_iid FILE "probe.json")

public:
    QObject *create(const QString &key, const QString &) override
    {
        const QString path = qEnvironmentVariable("CANEDA_D8_RUNS");
        if(key != QStringLiteral("caneda_embedded_rc") || path.isEmpty()) {
            return nullptr;
        }
        auto *session = new QObject;
        QTimer::singleShot(0, session, [path] {
            qApp->exit(runTests(QDir(path)) ? 0 : 1);
        });
        return session;
    }
};

#include "probe.moc"
