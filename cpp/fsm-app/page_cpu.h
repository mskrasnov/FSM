#pragma once

#include "splitpage.h"
#include "cpu.h"

class CpuPage : public SplitPage {
    Q_OBJECT
public:
    explicit CpuPage(QWidget* parent = nullptr);

    QString title() const override { return tr("Processors"); }
    QIcon   icon()  const override;
    void    refresh() override;

private slots:
    void onLoaded(const fsm::Processors& p, const fsm::Stat& s);
    void onError(const QString& msg);

private:
    fsm::CpuLoader* loader_ = nullptr;
    fsm::Processors lastProcessors_;
    fsm::Stat       lastStat_;
};
