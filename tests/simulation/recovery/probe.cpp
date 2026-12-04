#include <QAction>
#include <QApplication>
#include <QDialog>
#include <QDir>
#include <QGenericPlugin>
#include <QGraphicsItem>
#include <QGraphicsView>
#include <QMainWindow>
#include <QMenu>
#include <QTableView>
#include <QTest>
#include <QTimer>

namespace
{
    QAction *findAction(QMainWindow *window, const QString &name)
    {
        for(auto *menu : window->findChildren<QMenu *>()) {
            for(auto *action : menu->actions()) {
                if(action->objectName() == name)
                    return action;
            }
        }
        return nullptr;
    }

    bool editSource(QMainWindow *window, const QString &expression)
    {
        for(auto *view : window->findChildren<QGraphicsView *>()) {
            if(!view->isVisible() || !view->scene())
                continue;
            for(auto *item : view->scene()->items()) {
                // The behavioural source is the selectable item at this fixture coordinate.
                if(item->scenePos() != QPointF(100, 100) ||
                   !item->flags().testFlag(QGraphicsItem::ItemIsSelectable))
                    continue;
                view->scene()->clearSelection();
                item->setSelected(true);
                const QPoint point = view->mapFromScene(item->scenePos());
                bool edited = false;
                QTimer timer;
                timer.setSingleShot(true);
                QObject::connect(&timer, &QTimer::timeout, window, [&] {
                    auto *dialog = qobject_cast<QDialog *>(qApp->activeModalWidget());
                    if(!dialog)
                        return;
                    auto *table = dialog->findChild<QTableView *>();
                    if(table && table->model()) {
                        auto *model = table->model();
                        for(int row = 0; row < model->rowCount(); ++row) {
                            if(model->index(row, 0).data().toString() == "expression") {
                                edited = model->setData(model->index(row, 1), expression);
                                break;
                            }
                        }
                    }
                    if(edited)
                        dialog->accept();
                    else
                        dialog->reject();
                });
                timer.start(0);
                QTest::mouseDClick(view->viewport(), Qt::LeftButton, Qt::NoModifier, point);
                if(!edited)
                    qWarning() << "Could not edit the behavioural source in the property dialog";
                return edited;
            }
        }
        return false;
    }

    QString runSimulation(const QDir &root, QAction *start, QAction *wave,
                          QAction *log, bool succeeds)
    {
        if(!start->isEnabled())
            return {};
        const QStringList before = root.entryList({"run-*"}, QDir::Dirs);
        start->trigger();
        if(start->isEnabled() || wave->isEnabled())
            return {};
        for(int wait = 0; wait < 200; ++wait) {
            QTest::qWait(25);
            if(!start->isEnabled())
                continue;
            for(const auto &entry : root.entryList({"run-*"}, QDir::Dirs)) {
                if(before.contains(entry))
                    continue;
                const QDir run(root.filePath(entry));
                QFile diagnostics(run.filePath("simulation.log"));
                if(!log->isEnabled() || !diagnostics.open(QIODevice::ReadOnly))
                    return {};
                const bool hasRaw = QFileInfo::exists(run.filePath("result.raw"));
                if(wave->isEnabled() != succeeds || hasRaw != succeeds) {
                    qWarning().noquote() << "Wrong result state in" << entry
                                         << "wave enabled" << wave->isEnabled() << "RAW exists" << hasRaw;
                    return {};
                }
                if(!succeeds && !diagnostics.readAll().contains("Timestep too small"))
                    return {};
                qInfo().noquote() << (succeeds ? "success" : "aborted") << entry;
                return entry;
            }
        }
        return {};
    }

    bool exerciseRecovery(QMainWindow *window, const QDir &root)
    {
        auto *start = findAction(window, "simulate");
        auto *wave = findAction(window, "openSimulation");
        auto *log = findAction(window, "openLog");
        const QString valid = QStringLiteral("sin(1000*time)");
        const QString invalid = QStringLiteral("(time < 1m ? 0 : (v(out) > 0.5 ? 0 : 1))");
        if(!start || !wave || !log)
            return false;

        return !runSimulation(root, start, wave, log, true).isEmpty() &&
               editSource(window, invalid) &&
               !runSimulation(root, start, wave, log, false).isEmpty() &&
               editSource(window, valid) &&
               !runSimulation(root, start, wave, log, true).isEmpty() &&
               !runSimulation(root, start, wave, log, true).isEmpty();
    }
}

class RecoveryProbe : public QGenericPlugin
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID QGenericPluginFactoryInterface_iid FILE "probe.json")

public:
    QObject *create(const QString &key, const QString &) override
    {
        const QString runs = qEnvironmentVariable("CANEDA_D11_RUNS");
        if(key != QStringLiteral("caneda_simulation_recovery") || runs.isEmpty())
            return nullptr;
        auto *session = new QObject;
        QTimer::singleShot(0, session, [runs] {
            for(QWidget *widget : QApplication::topLevelWidgets()) {
                auto *window = qobject_cast<QMainWindow *>(widget);
                if(window && window->isVisible()) {
                    qApp->exit(exerciseRecovery(window, QDir(runs)) ? 0 : 1);
                    return;
                }
            }
            qApp->exit(1);
        });
        return session;
    }
};

#include "probe.moc"
