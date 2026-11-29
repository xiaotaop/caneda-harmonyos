#include <QApplication>
#include <QFile>
#include <QGenericPlugin>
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
            qApp->exit(recordRcCurve(path) ? 0 : 1);
        });
        return session;
    }
};

#include "probe.moc"
