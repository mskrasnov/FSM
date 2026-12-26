#pragma once

#include <QMainWindow>
#include <QTreeWidget>
#include <QStackedWidget>
#include <QTimer>

#include "datapage.h"
#include "cpu.h"
#include "cpu_freq.h"
#include "drm.h"
#include "firmware.h"

class MainWindow : public QMainWindow {
	Q_OBJECT
public:
	explicit MainWindow(QWidget *parent = nullptr);

private slots:
	void onTreeSelectionChanged();
	void onCpuLoaded(const fsm::Processors &p, const fsm::Stat &s);
	void onCpuFrequencyLoaded(const fsm::CpuFreq &f);
	void onDrmLoaded(const fsm::Video &v);
	void onFirmwareLoaded(const fsm::Firmware &fw);
	void onLoaderError(const QString &msg);

	void refreshCpuFreq();
	void refreshDrm();

	void exportHtml();
	void exportXml();
	void exportJson();

	void showAbout();

private:
	void buildMenu();
	void buildSidebar();
	void buildPages();
	void showError(const QString &msg);

	QTreeWidget *m_tree = nullptr;
	QStackedWidget *m_stack = nullptr;

	DataPage *m_pageCpu = nullptr;
	DataPage *m_pageCpuFreq = nullptr;
	DataPage *m_pageDrm = nullptr;
	DataPage *m_pageFrmw = nullptr;

	fsm::CpuLoader *m_cpuLdr = nullptr;
	fsm::CpuFreqLoader *m_cpuFreqLdr = nullptr;
	fsm::DrmLoader *m_drmLdr = nullptr;
	fsm::FirmwareLoader *m_frmwLdr = nullptr;

	QTimer *m_cpuFreqTimer = nullptr;
	QTimer *m_drmTimer = nullptr;

	fsm::Processors m_lastProcs;
	fsm::Stat m_lastStat;
	fsm::CpuFreq m_lastCpuFreq;
	fsm::Video m_lastVideo;
	fsm::Firmware m_lastFirmware;
};
