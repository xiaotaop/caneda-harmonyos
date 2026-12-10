#include "graphicsitem.h"
#include <QGenericPlugin>
#include <QTest>
#include <QtWidgets>

namespace {
QString exercisePopup(QMenu *popup, bool keyboard, bool cancel)
{
    auto *search = popup->findChild<QLineEdit *>();
    auto *tree = popup->findChild<QTreeView *>();
    if (!search || !tree || !search->hasFocus())
        return "Quick Insert did not open with the search field focused";

    if (!keyboard && !cancel) {
        for (const QString &query : {QString("zzznomatch"), QString("^Components$")}) {
            QTest::keyClicks(search, query);
            QTest::keyClick(search, Qt::Key_Down);
            if (!search->hasFocus()) return "Down moved focus away from an empty search";
            QTest::keyClick(search, Qt::Key_Return);
            if (!popup->isVisible() || !search->hasFocus())
                return "Enter on an empty or category-only result lost the search field";
            QTest::keyClick(search, Qt::Key_A, Qt::ControlModifier);
        }
    }
    QTest::keyClicks(search, "resistor");
    if (tree->currentIndex().data() != "Resistor")
        return "Search did not select the resistor";
    if (!keyboard) {
        QTest::keyClick(search, Qt::Key_Down);
        if (!tree->hasFocus() || tree->currentIndex().data() != "Resistor")
            return "Down did not focus the matching component";
    }
    QWidget *focused = keyboard ? static_cast<QWidget *>(search) : tree;
    QTest::keyClick(focused, cancel ? Qt::Key_Escape : Qt::Key_Return);
    return popup->isVisible() ? QString("Quick Insert stayed open after Esc or Enter") : QString();
}

QString run()
{
    QMainWindow *window = nullptr;
    for (auto *widget : qApp->topLevelWidgets())
        if (widget->isVisible() && qobject_cast<QMainWindow *>(widget))
            window = qobject_cast<QMainWindow *>(widget);
    if (!window) return "No visible main window";
    window->resize(1100, 700);
    window->activateWindow();
    if (!QTest::qWaitForWindowActive(window)) return "Main window did not become active";
    QGraphicsView *canvas = nullptr;
    for (auto *view : window->findChildren<QGraphicsView *>())
        if (view->isVisible() && view->inherits("Caneda::GraphicsView")) canvas = view;
    if (!canvas) return "No visible schematic";
    canvas->centerOn(0, 0);
    QAction *quickInsert = nullptr;
    QMenu *toolsMenu = nullptr;
    for (auto *menu : window->menuBar()->findChildren<QMenu *>())
        for (auto *action : menu->actions())
            if (action->objectName() == "quickInsert") {
                quickInsert = action;
                toolsMenu = menu;
            }
    if (!quickInsert || quickInsert->shortcut() != QKeySequence("I"))
        return "Quick Insert menu action or default shortcut missing";

    auto openQuickInsert = [&](bool keyboard, bool cancel) -> QString {
        QString result = "Quick Insert did not open";
        // Both entry points run QMenu::exec(), so type while its event loop is active.
        QTimer timer;
        timer.setSingleShot(true);
        QObject::connect(&timer, &QTimer::timeout, [&] {
            auto *popup = qobject_cast<QMenu *>(QApplication::activePopupWidget());
            if (popup) {
                result = exercisePopup(popup, keyboard, cancel);
                if (popup->isVisible()) popup->close();
            }
        });
        timer.start(20);
        if (keyboard) {
            QTest::keyClick(window->windowHandle(), Qt::Key_I);
        } else {
            auto *bar = window->menuBar();
            QTest::mouseClick(bar, Qt::LeftButton, {},
                              bar->actionGeometry(toolsMenu->menuAction()).center());
            if (!toolsMenu->isVisible()) return "Tools menu did not open";
            QTest::mouseClick(toolsMenu, Qt::LeftButton, {},
                              toolsMenu->actionGeometry(quickInsert).center());
        }
        QApplication::processEvents();
        return result;
    };

    auto componentCount = [&] {
        int count = 0;
        for (auto *item : canvas->scene()->items())
            if (item->type() == Caneda::GraphicsItem::ComponentType) ++count;
        return count;
    };
    const QPoint empty = canvas->viewport()->mapTo(window, canvas->mapFromScene(QPointF(0, 60)));
    QTest::mouseClick(window->windowHandle(), Qt::LeftButton, {}, empty);
    for (bool keyboard : {true, false}) {
        const int before = componentCount();
        QString result = openQuickInsert(keyboard, true);
        if (!result.isEmpty()) return result;
        if (QApplication::activePopupWidget() || !canvas->hasFocus())
            return "Cancel did not restore canvas focus";
        QTest::mouseClick(window->windowHandle(), Qt::LeftButton, {}, empty);
        if (componentCount() != before) return "Cancel left a component pending placement";
        qInfo() << (keyboard ? "shortcut / search" : "menu / results") << "cancelled; canvas focused; components" << before;

        result = openQuickInsert(keyboard, false);
        if (!result.isEmpty()) return result;
        const QPointF target(keyboard ? -40 : 40, 0);
        const QPoint hit = canvas->mapFromScene(target);
        if (!canvas->viewport()->rect().contains(hit)) return "Placement outside viewport";
        QTest::mouseClick(window->windowHandle(), Qt::LeftButton, {},
                          canvas->viewport()->mapTo(window, hit));
        QTest::keyClick(window->windowHandle(), Qt::Key_Escape);
        bool placed = false;
        for (auto *item : canvas->scene()->items())
            if (item->type() == Caneda::GraphicsItem::ComponentType && item->scenePos() == target)
                placed = true;
        if (!placed) return "No component at target";
        if (!canvas->hasFocus()) {
            qWarning() << "Focus after placement:" << qApp->focusWidget() << qApp->activePopupWidget();
            return "Canvas lost focus after placement";
        }
        qInfo() << (keyboard ? "shortcut" : "menu action") << "placed component at" << target;
    }
    return {};
}
}

class QuickInsertProbe : public QGenericPlugin {
    Q_OBJECT
    Q_PLUGIN_METADATA(IID QGenericPluginFactoryInterface_iid FILE "probe.json")
public:
    QObject *create(const QString &key, const QString &) override {
        if (key != "caneda_d10") return nullptr;
        auto *session = new QObject;
        QTimer::singleShot(500, session, [] {
            const QString error = run();
            if (!error.isEmpty()) qCritical() << error;
            qApp->exit(error.isEmpty() ? 0 : 1);
        });
        return session;
    }
};
#include "probe.moc"
