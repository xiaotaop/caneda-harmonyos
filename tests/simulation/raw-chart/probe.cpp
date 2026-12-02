#include <QApplication>
#include <QAction>
#include <QFile>
#include <QFileDialog>
#include <QGenericPlugin>
#include <QMainWindow>
#include <QMenu>
#include <QTextStream>
#include <QTimer>
#include <qwt_plot.h>
#include <qwt_plot_curve.h>

namespace {

bool recordRcCurve(const QString &path)
{
    for (QWidget *widget : QApplication::allWidgets()) {
        auto *plot = qobject_cast<QwtPlot *>(widget);
        if (!plot || !plot->isVisible())
            continue;
        if (plot->axisTitle(QwtPlot::xBottom).text() != QStringLiteral("Time [s]") ||
            plot->axisTitle(QwtPlot::yLeft).text() != QStringLiteral("Voltage [V]"))
            continue;

        for (QwtPlotItem *item : plot->itemList(QwtPlotItem::Rtti_PlotCurve)) {
            auto *curve = static_cast<QwtPlotCurve *>(item);
            if (curve->title().text() != QStringLiteral("v(out)"))
                continue;

            QFile file(path);
            if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
                return false;

            QTextStream stream(&file);
            stream.setRealNumberPrecision(17);
            for (size_t i = 0; i < curve->dataSize(); ++i) {
                const QPointF point = curve->sample(static_cast<int>(i));
                stream << point.x() << ' ' << point.y() << '\n';
            }
            stream.flush();
            return stream.status() == QTextStream::Ok;
        }
    }
    return false;
}

bool saveRawCopy(const QString &path)
{
    for (QWidget *widget : QApplication::topLevelWidgets()) {
        auto *window = qobject_cast<QMainWindow *>(widget);
        if (!window || !window->isVisible())
            continue;
        for (QMenu *menu : window->findChildren<QMenu *>()) {
            for (QAction *action : menu->actions()) {
                if (action->objectName() != QStringLiteral("fileSaveAs"))
                    continue;
                QTimer::singleShot(0, window, [path] {
                    auto *dialog = qobject_cast<QFileDialog *>(qApp->activeModalWidget());
                    if (dialog) {
                        dialog->selectFile(path);
                        QMetaObject::invokeMethod(dialog, "accept");
                    }
                });
                action->trigger();
                return QFile::exists(path);
            }
        }
    }
    return false;
}

} // namespace

class RawChartProbe : public QGenericPlugin
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID QGenericPluginFactoryInterface_iid FILE "probe.json")

public:
    QObject *create(const QString &key, const QString &) override
    {
        const QString path = qEnvironmentVariable("CANEDA_RAW_TRACE");
        if (key != QStringLiteral("caneda_raw_chart") || path.isEmpty())
            return nullptr;

        auto *session = new QObject;
        QTimer::singleShot(0, session, [path] {
            const QString copy = qEnvironmentVariable("CANEDA_RAW_COPY");
            const bool recorded = recordRcCurve(path);
            qApp->exit(recorded && (copy.isEmpty() || saveRawCopy(copy)) ? 0 : 1);
        });
        return session;
    }
};

#include "probe.moc"
