#ifndef CANEDA_NGSPICESIMULATION_H
#define CANEDA_NGSPICESIMULATION_H

#include <QString>

namespace Caneda
{
    // Runs on a worker thread. Returns an empty error string on success.
    QString runNgspice(const QString &directory);
}

#endif
