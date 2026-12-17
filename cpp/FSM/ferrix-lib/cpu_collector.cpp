#include "cpu_collector.h"

namespace ferrix::cpu {

void Collector::collectProcessors() {
    auto p = Processors::create();
    if(!p) {
        emit error(QStringLiteral("Cannot read /proc/cpuinfo"));
        return;
    }
    emit processorsReady(*p);
}

void Collector::collectStat() {
    auto s = Stat::create();
    if(!s) {
        emit error(QStringLiteral("Cannot read /proc/stat"));
        return;
    }
    emit statReady(*s);
}

} // namespace ferrix::cpu