#include "mainwindow.h"
#include "cpu.h"
#include "drm.h"
#include "firmware.h"

#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QSplitter>
#include <QMessageBox>
#include <QFileDialog>
#include <QTextStream>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QXmlStreamWriter>
#include <QColor>
#include <qnamespace.h>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
	setWindowTitle(tr("Ferrix System Monitor [v0.10.0]"));
	resize(780, 470);

	buildMenu();
	buildSidebar();
	buildPages();

	auto *splitter = new QSplitter(this);
	splitter->addWidget(m_tree);
	splitter->addWidget(m_stack);
	splitter->setStretchFactor(0, 0);
	splitter->setStretchFactor(1, 1);
	setCentralWidget(splitter);

	m_cpuLdr = new fsm::CpuLoader(this);
	m_cpuFreqLdr = new fsm::CpuFreqLoader(this);
	m_drmLdr = new fsm::DrmLoader(this);
	m_frmwLdr = new fsm::FirmwareLoader(this);

	connect(m_cpuLdr, &fsm::CpuLoader::loaded,
			this, &MainWindow::onCpuLoaded);
	connect(m_cpuFreqLdr, &fsm::CpuFreqLoader::loaded,
			this, &MainWindow::onCpuFrequencyLoaded);
	connect(m_drmLdr, &fsm::DrmLoader::loaded,
			this, &MainWindow::onDrmLoaded);
	connect(m_frmwLdr, &fsm::FirmwareLoader::loaded,
			this, &MainWindow::onFirmwareLoaded);

	connect(m_cpuLdr, &fsm::CpuLoader::error,
			this, &MainWindow::onLoaderError);
	connect(m_cpuFreqLdr, &fsm::CpuFreqLoader::error,
			this, &MainWindow::onLoaderError);
	connect(m_drmLdr, &fsm::DrmLoader::error,
			this, &MainWindow::onLoaderError);
	connect(m_frmwLdr, &fsm::FirmwareLoader::error,
			this, &MainWindow::onLoaderError);

	m_cpuFreqTimer = new QTimer(this);
	m_cpuFreqTimer->setInterval(1000);
	connect(m_cpuFreqTimer, &QTimer::timeout,
			this, &MainWindow::refreshCpuFreq);

	m_drmTimer = new QTimer(this);
	m_drmTimer->setInterval(10000);
	connect(m_drmTimer, &QTimer::timeout,
			this, &MainWindow::refreshDrm);

	m_cpuLdr->loadAsync();
}

void MainWindow::buildMenu() {
	auto *fileMenu = menuBar()->addMenu(tr("File"));
	connect(fileMenu->addAction(tr("Exit")), &QAction::triggered,
			this, &QWidget::close);
	
	auto *exportMenu = menuBar()->addMenu(tr("Export"));
	connect(exportMenu->addAction("HTML"), &QAction::triggered,
			this, &MainWindow::exportHtml);
	connect(exportMenu->addAction("XML"), &QAction::triggered,
			this, &MainWindow::exportXml);
	connect(exportMenu->addAction("JSON"), &QAction::triggered,
			this, &MainWindow::exportJson);

	auto *helpMenu = menuBar()->addMenu(tr("Help"));
	connect(helpMenu->addAction(tr("About FSM")), &QAction::triggered,
			this, &MainWindow::showAbout);
}

void MainWindow::buildSidebar() {
	m_tree = new QTreeWidget(this);
	m_tree->setHeaderHidden(true);
	m_tree->setMinimumWidth(220);

	auto *hardware = new QTreeWidgetItem(m_tree, {tr("Hardware")});
	hardware->setExpanded(true);

	auto makeItem = [&](const QString &title, int pageIndex) {
		auto *it = new QTreeWidgetItem(hardware, {title});
		it->setData(0, Qt::UserRole, pageIndex);
		return it;
	};

	QStringList items = {
		tr("Processors"), tr("CPU Frequency"),
		tr("Displays"), tr("Firmware"),
	};
	int i = 0;
	for(const QString &item : items) {
		makeItem(item, i);
		i++;
	}

	connect(m_tree, &QTreeWidget::itemSelectionChanged,
			this, &MainWindow::onTreeSelectionChanged);
}

void MainWindow::buildPages() {
	m_stack = new QStackedWidget(this);

	m_pageCpu = new DataPage(this);
	m_pageCpu->addSection(tr("Processors"), {"#", tr("Model")});
	m_pageCpu->addSection(tr("Parameters"), {"Parameter", "Value"});

	m_stack->addWidget(m_pageCpu);
}

void MainWindow::onTreeSelectionChanged() {
	auto *item = m_tree->currentItem();
	if(!item) return;
	QVariant v = item->data(0, Qt::UserRole);
	if(!v.isValid()) return;

	int page = v.toInt();
	m_stack->setCurrentIndex(page);

	m_cpuFreqTimer->stop();
	m_drmTimer->stop();

	switch(page) {
		case 0: m_cpuLdr->loadAsync(); break;
		case 1: refreshCpuFreq(); m_cpuFreqTimer->start(); break;
		case 2: refreshDrm(); m_drmTimer->start(); break;
		case 3: m_frmwLdr->loadAsync(); break;
	}
}

void MainWindow::onCpuLoaded(const fsm::Processors &p, const fsm::Stat &s) {
	m_lastProcs = p;
	m_lastStat = s;

	QVector<QStringList> listRows;
	for(const fsm::CPU &cpu : p.entries) {
		QString idx = cpu.processor
			? QStringLiteral("#%1").arg(*cpu.processor)
			: "#?";
		listRows.append({idx, cpu.model_name.value_or("-")});
	}
	m_pageCpu->model(0)->setRows(listRows);

	QVector<QStringList> detailRows;
	if(!p.entries.isEmpty()) {
		const fsm::CPU &c = p.entries.first();
		auto add = [&](const QString &k, const QString &v) {
			detailRows.append({k, v});
		};

		add(tr("Model"), c.model_name.value_or("-"));
		add(tr("Vendor"), c.vendor_id.value_or("-"));
	}
	m_pageCpu->model(1)->setRows(detailRows);
}
