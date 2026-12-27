#include <QApplication>

#include "cpu.h"
#include "cpu_freq.h"
#include "drm.h"
#include "firmware.h"
#include "mainwindow.h"

int main(int argc, char** argv) {
    QApplication app(argc, argv);

    qRegisterMetaType<fsm::Processors>();
    qRegisterMetaType<fsm::Stat>();
    qRegisterMetaType<fsm::CpuFreq>();
    qRegisterMetaType<fsm::Video>();
    qRegisterMetaType<fsm::Firmware>();

    MainWindow w;
    w.show();
    return app.exec();
}
