#include "mainwindow.h"
#include "ferrix-lib/cpu_collector.h"

#include <QThread>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    qRegisterMetaType<ferrix::cpu::Processors>("ferrix::cpu::Processors");
    qRegisterMetaType<ferrix::cpu::Stat>("ferrix::cpu::Stat");

    auto *thread = new QThread(this);
    auto *collector = new ferrix::cpu::Collector;

    collector->moveToThread(thread);
    connect(thread, &QThread::finished, collector, &QObject::deleteLater);
    thread->start();
}

MainWindow::~MainWindow() = default;
