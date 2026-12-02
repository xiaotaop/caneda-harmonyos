#include "port.h"
#include <QtWidgets>
#include <QGenericPlugin>
#include <QTest>

namespace {
QString check(QMainWindow *window, QDir output, QJsonArray &steps)
{
    if (!window->windowTitle().contains("d4-rc.xsch"))
        return "Open a copy of the D4 RC schematic";
    QGraphicsView *canvas = nullptr;
    for (auto *view : window->findChildren<QGraphicsView *>())
        if (view->isVisible() && view->inherits("Caneda::GraphicsView"))
            canvas = view;
    if (!canvas) return "Missing schematic view";

    QAction *redo = nullptr;
    for (auto *menu : window->findChildren<QMenu *>())
        for (auto *action : menu->actions())
            if (action->objectName() == "editRedo") redo = action;
    if (!redo) return "Missing Redo action";

    window->resize(900, 620);
    window->activateWindow();
    if (!QTest::qWaitForWindowActive(window)) return "Window inactive";
    const QSize small = canvas->viewport()->size();
    const QTransform originalTransform = canvas->transform();
    const QPointF resistor(-80, 0), capacitor(80, 0);
    auto record = [&](const QString &step, bool expectResistor) {
        QList<QPointF> positions;
        int wires = 0;
        QList<Caneda::Port *> pins, ends;
        for (auto *item : canvas->scene()->items()) {
            if (item->type() == Caneda::GraphicsItem::ComponentType) {
                positions.append(item->scenePos());
                pins.append(static_cast<Caneda::GraphicsItem *>(item)->ports());
            }
            if (item->type() == Caneda::GraphicsItem::WireType) {
                ++wires;
                ends.append(static_cast<Caneda::GraphicsItem *>(item)->ports());
            }
        }
        QList<QPointF> joined;
        for (auto *end : ends)
            for (auto *pin : pins)
                if (pin->scenePos() == end->scenePos() && pin->connections()->contains(end)
                    && end->connections()->contains(pin))
                    joined.append(pin->scenePos());
        const QSize viewport = canvas->viewport()->size();
        const QPoint hit = canvas->mapFromScene(resistor);
        steps.append(QJsonObject{{"step", step}, {"components", positions.size()},
            {"resistorAtOriginalPosition", positions.contains(resistor)}, {"wires", wires},
            {"connectedInnerPins", joined.size()},
            {"window", QJsonArray{window->width(), window->height()}},
            {"viewport", QJsonArray{viewport.width(), viewport.height()}},
            {"resistorPixel", QJsonArray{hit.x(), hit.y()}}});
        return positions.contains(capacitor) && positions.contains(resistor) == expectResistor
            && positions.size() == (expectResistor ? 2 : 1) && wires == 1
            && joined.contains(QPointF(60, 0)) && joined.contains(QPointF(-60, 0)) == expectResistor
            && joined.size() == positions.size()
            && canvas->transform() == originalTransform;
    };
    auto selectResistor = [&]() {
        const QPoint hit = canvas->mapFromScene(resistor);
        if (!canvas->viewport()->rect().contains(hit)) return false;
        const QPoint target = canvas->viewport()->mapTo(window, hit);
        QTest::mouseClick(window->windowHandle(), Qt::LeftButton, {}, target);
        const auto selection = canvas->scene()->selectedItems();
        return selection.size() == 1 && selection.first()->type() == Caneda::GraphicsItem::ComponentType
            && selection.first()->scenePos() == resistor;
    };
    if (!record("initial", true) || !selectResistor()) return "Could not select the original resistor";
    QTest::keyClick(window->windowHandle(), Qt::Key_Delete);
    if (!record("delete", false)) return "Delete did not remove only R1";

    window->resize(1200, 780);
    QApplication::processEvents();
    const QSize large = canvas->viewport()->size();
    if (large.width() <= small.width() || large.height() <= small.height())
        return "Canvas did not grow with the window";
    QTest::keyClick(window->windowHandle(), Qt::Key_Z, Qt::ControlModifier);
    if (!record("undo-in-large-window", true) || !selectResistor() || !redo->isEnabled())
        return "Undo did not restore the drawing and enable Redo";
    redo->trigger();
    if (!record("redo-in-large-window", false) || redo->isEnabled())
        return "Redo did not reapply the deletion";

    window->resize(900, 620);
    QApplication::processEvents();
    QTest::keyClick(window->windowHandle(), Qt::Key_Z, Qt::ControlModifier);
    if (canvas->viewport()->size() != small || !record("undo-in-restored-window", true) || !selectResistor())
        return "Restored layout or hit testing failed after undo";
    if (!window->grab().save(output.filePath("restored.png"))) return "Screenshot failed";
    return {};
}
}

class UndoResizeProbe : public QGenericPlugin {
    Q_OBJECT
    Q_PLUGIN_METADATA(IID QGenericPluginFactoryInterface_iid FILE "probe.json")
public:
    QObject *create(const QString &key, const QString &) override {
        const QString path = qEnvironmentVariable("CANEDA_D9_OUTPUT");
        if (key != "caneda_d9" || path.isEmpty()) return nullptr;
        QSettings::setDefaultFormat(QSettings::IniFormat);
        QSettings::setPath(QSettings::IniFormat, QSettings::UserScope, QDir(path).filePath("settings"));
        auto *session = new QObject;
        QTimer::singleShot(1000, session, [path] {
            QJsonArray steps;
            QString error = "No visible main window";
            for (auto *widget : qApp->topLevelWidgets()) {
                auto *window = qobject_cast<QMainWindow *>(widget);
                if (window && window->isVisible()) {
                    error = check(window, QDir(path), steps);
                    break;
                }
            }
            const auto bytes = QJsonDocument(QJsonObject{{"error", error}, {"steps", steps},
                {"qt", qVersion()}, {"platform", QGuiApplication::platformName()}}).toJson();
            QFile file(QDir(path).filePath("undo-resize.json"));
            const bool saved = file.open(QIODevice::WriteOnly) && file.write(bytes) == bytes.size() && file.flush();
            qApp->exit(saved && error.isEmpty() ? 0 : 1);
        });
        return session;
    }
};
#include "probe.moc"
