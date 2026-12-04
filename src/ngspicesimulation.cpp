#include "ngspicesimulation.h"

#include <QByteArrayList>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QMutex>
#include <QVector>

#include <sharedspice.h>

namespace
{
    struct Engine {
        QMutex mutex;
        QByteArray diagnostics;
        bool initialized = false;
        bool exited = false;
        bool hasCircuit = false;
        bool analysisAborted = false;
    };

    int captureOutput(char *message, int, void *context)
    {
        auto &engine = *static_cast<Engine *>(context);
        const QByteArray line(message);
        engine.diagnostics.append(line).append('\n');
        // ngspice can return 0 from run and retain a partial plot on abort.
        if(line.startsWith("stderr ") && line.trimmed().endsWith("simulation(s) aborted")) {
            engine.analysisAborted = true;
        }
        return 0;
    }

    int controlledExit(int, bool, bool, int, void *context)
    {
        static_cast<Engine *>(context)->exited = true;
        return 0;
    }

    int command(QByteArray text)
    {
        return ngSpice_Command(text.data());
    }

    bool hasNewPlot()
    {
        char *plot = ngSpice_CurPlot();
        if(!plot || QByteArray(plot) == "const") {
            return false;
        }
        char **vectors = ngSpice_AllVecs(plot);
        if(!vectors || !vectors[0] || !vectors[1]) {
            return false;
        }
        const auto first = ngGet_Vec_Info(vectors[0]);
        const int points = first ? first->v_length : 0;
        const auto second = ngGet_Vec_Info(vectors[1]);
        return points > 0 && second && second->v_length == points;
    }

    QString simulate(Engine &engine, const QString &directory)
    {
        const QDir run(directory);
        QFile input(run.filePath("input.net"));
        if(!input.open(QIODevice::ReadOnly | QIODevice::Text)) {
            return QStringLiteral("Cannot read the exported netlist.");
        }
        QByteArrayList lines = input.readAll().split('\n');
        if(input.error() != QFileDevice::NoError) {
            return QStringLiteral("Cannot read the exported netlist.");
        }
        QVector<char *> deck;
        deck.reserve(lines.size() + 1);
        for(QByteArray &line : lines) {
            deck.append(line.data());
        }
        deck.append(nullptr);

        if(!engine.initialized && !engine.exited) {
            engine.initialized = ngSpice_Init(captureOutput, nullptr, controlledExit,
                                             nullptr, nullptr, nullptr, &engine) == 0;
        }
        if(!engine.initialized || engine.exited) {
            return QStringLiteral("Could not initialize libngspice.");
        }
        if(command("destroy all") || (engine.hasCircuit && command("remcirc")) ||
           engine.exited || QByteArray(ngSpice_CurPlot()) != "const") {
            return QStringLiteral("Could not clear the previous ngspice run.");
        }

        engine.hasCircuit = true;
        if(ngSpice_Circ(deck.data()) || engine.exited) {
            return QStringLiteral("ngspice could not load the netlist. See simulation.log.");
        }
        const int runStatus = command("run");
        if(engine.analysisAborted) {
            return QStringLiteral("ngspice stopped before completing the simulation. See simulation.log.");
        }
        if(runStatus || engine.exited || !hasNewPlot()) {
            return QStringLiteral("ngspice did not produce a plot. See simulation.log.");
        }

        const QString rawPath = run.filePath("result.raw");
        for(QChar character : QStringLiteral("\"$\x60\\\n\r")) {
            if(rawPath.contains(character)) {
                return QStringLiteral("Unsupported result path.");
            }
        }
        // The write command treats direct quotes as part of the filename.
        const int setPath = command("set caneda_raw_file = \"" + QFile::encodeName(rawPath) + "\"");
        if(command("set filetype=ascii") ||
           setPath || command("write $caneda_raw_file all") ||
           engine.exited || QFileInfo(rawPath).size() <= 0) {
            QFile::remove(rawPath);
            return QStringLiteral("ngspice could not write the result.");
        }
        return {};
    }
}

QString Caneda::runNgspice(const QString &directory)
{
    // libngspice retains the callback context for the lifetime of the process.
    static Engine *const engine = new Engine;
    QMutexLocker lock(&engine->mutex);
    engine->diagnostics.clear();
    engine->analysisAborted = false;
    const QString error = simulate(*engine, directory);
    QFile log(QDir(directory).filePath("simulation.log"));
    if(!log.open(QIODevice::WriteOnly) ||
       log.write(engine->diagnostics) != engine->diagnostics.size() || !log.flush()) {
        return error.isEmpty() ? QStringLiteral("Could not write the simulation log.") : error;
    }
    return error;
}
