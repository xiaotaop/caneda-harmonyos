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
    struct SimulationActions {
        QAction *start = nullptr;
        QAction *result = nullptr;
        QAction *log = nullptr;
        QAction *netlist = nullptr;
    };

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

    bool testRun(QTabWidget *tabs, const SimulationActions &actions, const QDir &root,
                 const QString &name, const QByteArray &componentLine, bool succeeds)
    {
        if(!selectTab(tabs, name)) {
            return false;
        }
        const QStringList before = root.entryList({"run-*"}, QDir::Dirs);
        if(!actions.start->isEnabled()) {
            return false;
        }
        actions.start->trigger();
        if(actions.start->isEnabled() || actions.result->isEnabled() ||
           actions.log->isEnabled() || !actions.netlist->isEnabled()) {
            qWarning() << "Unexpected actions while running" << name;
            return false;
        }
        // Finish the first run in the background with an untouched schematic active.
        bool otherTabActive = before.isEmpty();
        if(otherTabActive && !selectTab(tabs, "rc-invalid.xsch")) {
            return false;
        }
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
                if(otherTabActive) {
                    if(!tabs->tabText(tabs->currentIndex()).contains("rc-invalid.xsch") ||
                       !actions.start->isEnabled() || actions.result->isEnabled() ||
                       actions.log->isEnabled() || actions.netlist->isEnabled()) {
                        qWarning() << "Background run changed the other schematic's actions";
                        return false;
                    }
                    if(!selectTab(tabs, name)) {
                        return false;
                    }
                    otherTabActive = false;
                }
                if(!actions.start->isEnabled()) {
                    continue; // The worker wrote the log before the UI received finished().
                }
                if(actions.result->isEnabled() != succeeds || !actions.log->isEnabled() ||
                   !actions.netlist->isEnabled()) {
                    qWarning() << "Unexpected actions after completion" << name;
                    return false;
                }
                if(!netlist.open(QIODevice::ReadOnly)) {
                    return false;
                }
                const QByteArray deck = netlist.readAll();
                if(!deck.contains("\n" + componentLine) || !deck.endsWith(".end\n") ||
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
            SimulationActions actions;
            for(auto *menu : window->menuBar()->actions()) {
                if(menu->menu() && menu->text().remove('&') == "Tools") {
                    for(auto *action : menu->menu()->actions()) {
                        if(action->objectName() == "simulate") {
                            actions.start = action;
                        } else if(action->objectName() == "openSimulation") {
                            actions.result = action;
                        } else if(action->objectName() == "openLog") {
                            actions.log = action;
                        } else if(action->objectName() == "openNetlist") {
                            actions.netlist = action;
                        }
                    }
                }
            }
            if(!tabs || !actions.start || !actions.result || !actions.log || !actions.netlist ||
               !testRun(tabs, actions, root, "rc-original.xsch", "RR1 in out 1k", true) ||
               !testRun(tabs, actions, root, "rc-invalid.xsch", "RR1 in out invalid", false) ||
               !testRun(tabs, actions, root, "rc-edited.xsch", "RR1 in out 2k", true)) {
                return false;
            }
            const QString diode = QStringLiteral("diode-rectifier.xsch");
            if(selectTab(tabs, diode) &&
               (!testRun(tabs, actions, root, diode, "DD1 in out D", true) ||
                !testRun(tabs, actions, root, diode, "DD1 in out D", true))) {
                return false;
            }
            if(!testRun(tabs, actions, root, "rc-original.xsch", "RR1 in out 1k", true)) {
                return false;
            }
            const int before = tabs->count();
            selectTab(tabs, "rc-invalid.xsch");
            if(actions.result->isEnabled()) {
                return false;
            }
            actions.result->trigger();
            if(tabs->count() != before) {
                return false;
            }
            selectTab(tabs, "rc-original.xsch");
            for(int wait = 0; wait < 20 && tabs->count() == before; ++wait) {
                actions.result->trigger();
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
