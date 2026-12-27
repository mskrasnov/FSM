#pragma once

#include "splitpage.h"
#include "cpu_freq.h"

#include <QTimer>

class CpuFreqPage : public SplitPage {
    Q_OBJECT
public:
    explicit CpuFreqPage(QWidget* parent = nullptr);

    QString title() const override { return tr("CPU Frequencies"); }
    QIcon   icon()  const override;
    void    refresh() override;
    void    onActivated() override;
    void    onDeactivated() override;

private slots:
    void onLoaded(const fsm::CpuFreq& f);
    void onError(const QString& msg);

private:
    fsm::CpuFreqLoader* loader_ = nullptr;
    QTimer*             timer_  = nullptr;
    fsm::CpuFreq        last_;
};
