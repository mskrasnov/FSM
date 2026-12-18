#ifndef CPU_COLLECTOR_H
#define CPU_COLLECTOR_H

#include "cpu.h"

#include <QObject>

namespace ferrix::cpu {

class Collector : public QObject {
    Q_OBJECT
public:
    explicit Collector(QObject *parent = nullptr) : QObject(parent) {}

public slots:
    void collectProcessors();
    void collectStat();

signals:
    void processorsReady(const ferrix::cpu::Processors &data);
    void statReady(const ferrix::cpu::Stat &data);
    void error(const QString &message);
};

} // namespace ferrix::cpu

#endif // CPU_COLLECTOR_H
