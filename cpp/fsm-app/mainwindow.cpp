#include "mainwindow.h"

#include <QAction>
#include <QApplication>
#include <QCheckBox>
#include <QDesktopServices>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFileDialog>
#include <QFormLayout>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QSplitter>
#include <QStatusBar>
#include <QStyle>
#include <QTextStream>
#include <QUrl>
#include <QXmlStreamWriter>

#include "page_cpu.h"
#include "page_cpufreq.h"
#include "page_drm.h"
#include "page_firmware.h"

namespace {

QIcon themedIcon(const QString& name, QStyle::StandardPixmap fallback) {
    QIcon icon = QIcon::fromTheme(name);
    if (!icon.isNull()) return icon;
    return QApplication::style()->standardIcon(fallback);
}

} // namespace

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle(tr("FSM v0.10.0 [ALPHA] - https://mskrasnov.github.io/fsm"));
    resize(780, 470);

    buildMenu();
    buildToolbar();
    buildSidebar();
    buildStatusBar();
    buildPages();

    auto* splitter = new QSplitter(this);
    splitter->addWidget(tree_);
    splitter->addWidget(stack_);
    splitter->setStretchFactor(0, 0);
    splitter->setStretchFactor(1, 1);
    setCentralWidget(splitter);

    QTreeWidgetItem* root = tree_->topLevelItem(0);
    if (root && root->childCount() > 0)
        tree_->setCurrentItem(root->child(0));
}

void MainWindow::buildMenu() {
    auto* fileMenu = menuBar()->addMenu(tr("File"));
    connect(fileMenu->addAction(tr("Quit")), &QAction::triggered, this, &QWidget::close);

    auto* exportMenu = menuBar()->addMenu(tr("Export"));
    connect(exportMenu->addAction(tr("HTML")), &QAction::triggered, this, &MainWindow::exportHtml);
    connect(exportMenu->addAction(tr("XML")),  &QAction::triggered, this, &MainWindow::exportXml);
    connect(exportMenu->addAction(tr("JSON")), &QAction::triggered, this, &MainWindow::exportJson);

    auto* helpMenu = menuBar()->addMenu(tr("Help"));
    connect(helpMenu->addAction(tr("About")), &QAction::triggered, this, &MainWindow::showAbout);
}

void MainWindow::buildToolbar() {
    toolbar_ = addToolBar(tr("Master panel"));
    toolbar_->setMovable(false);
    toolbar_->setIconSize(QSize(16, 16));
    toolbar_->setToolButtonStyle(Qt::ToolButtonIconOnly);

    auto* refreshAct = toolbar_->addAction(
        themedIcon("view-refresh", QStyle::SP_BrowserReload), tr("Refresh"));
    connect(refreshAct, &QAction::triggered, this, &MainWindow::refreshCurrent);

    auto* exportAct = toolbar_->addAction(
        themedIcon("document-export", QStyle::SP_DialogSaveButton), tr("Export manager"));
    auto* exportMenu = new QMenu(this);
    connect(exportMenu->addAction(tr("HTML")), &QAction::triggered, this, &MainWindow::exportHtml);
    connect(exportMenu->addAction(tr("XML")),  &QAction::triggered, this, &MainWindow::exportXml);
    connect(exportMenu->addAction(tr("JSON")), &QAction::triggered, this, &MainWindow::exportJson);
    exportAct->setMenu(exportMenu);

    toolbar_->addSeparator();

    auto* settingsAct = toolbar_->addAction(
        themedIcon("preferences-system", QStyle::SP_FileDialogDetailedView),
        tr("Настройки"));
    connect(settingsAct, &QAction::triggered, this, &MainWindow::openSettings);

    auto* siteAct = toolbar_->addAction(
        themedIcon("applications-internet", QStyle::SP_ComputerIcon), tr("Site"));
    connect(siteAct, &QAction::triggered, this, &MainWindow::openWebsite);

    auto* aboutAct = toolbar_->addAction(
        themedIcon("help-about", QStyle::SP_MessageBoxInformation), tr("About"));
    connect(aboutAct, &QAction::triggered, this, &MainWindow::showAbout);
}

void MainWindow::buildSidebar() {
    tree_ = new QTreeWidget(this);
    tree_->setHeaderHidden(true);
    tree_->setMinimumWidth(200);

    auto* computer = new QTreeWidgetItem(tree_, {tr("Hardware")});
    computer->setExpanded(true);

    connect(tree_, &QTreeWidget::itemSelectionChanged,
            this, &MainWindow::onTreeSelectionChanged);
}

void MainWindow::buildPages() {
    stack_ = new QStackedWidget(this);

    auto addPage = [&](Page* page) {
        pages_.push_back(page);
        stack_->addWidget(page);

        QTreeWidgetItem* root = tree_->topLevelItem(0);
        auto* item = new QTreeWidgetItem(root, {page->title()});
        item->setIcon(0, page->icon());
        item->setData(0, Qt::UserRole, pages_.size() - 1);

        connect(page, &Page::errorOccurred, this, &MainWindow::onPageError);
    };

    addPage(new CpuPage(this));
    addPage(new CpuFreqPage(this));
    addPage(new DrmPage(this));
    addPage(new FirmwarePage(this));
}

void MainWindow::buildStatusBar() {
    statusPage_ = new QLabel(tr(""), this);
    statusCopy_ = new QLabel(tr("Copyright (c) 2025–2027 Michail Krasnov <mskrasnov07@ya.ru>. GPL-3.0-or-later."), this);

    statusBar()->addWidget(statusPage_);
    statusBar()->addPermanentWidget(statusCopy_);
}

void MainWindow::onTreeSelectionChanged() {
    auto* item = tree_->currentItem();
    if (!item) return;
    QVariant v = item->data(0, Qt::UserRole);
    if (!v.isValid()) return;
    int idx = v.toInt();
    if (idx < 0 || idx >= pages_.size()) return;

    if (currentPage_ >= 0 && currentPage_ < pages_.size())
        pages_[currentPage_]->onDeactivated();

    currentPage_ = idx;
    Page* page = pages_[currentPage_];
    stack_->setCurrentWidget(page);
    if (statusPage_) statusPage_->setText(page->title());
    page->onActivated();
}

void MainWindow::refreshCurrent() {
    if (currentPage_ >= 0 && currentPage_ < pages_.size())
        pages_[currentPage_]->refresh();
}

void MainWindow::onPageError(const QString& msg) {
    QMessageBox::critical(this, tr("Error"), msg);
}

void MainWindow::exportHtml() {
    QString path = QFileDialog::getSaveFileName(this, tr("Export HTML"),
                                                "fsm.html", "HTML (*.html)");
    if (path.isEmpty()) return;
    QFile f(path);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::critical(this, tr("Error"), f.errorString());
        return;
    }
    QTextStream out(&f);
    out << "<!DOCTYPE html><html><head><meta charset='utf-8'><title>FSM</title></head><body>\n";
    out << "<h1>FSM export</h1>\n</body></html>\n";
}

void MainWindow::exportXml() {
    QString path = QFileDialog::getSaveFileName(this, tr("Export XML"),
                                                "fsm.xml", "XML (*.xml)");
    if (path.isEmpty()) return;
    QFile f(path);
    if (!f.open(QIODevice::WriteOnly)) {
        QMessageBox::critical(this, tr("Error"), f.errorString());
        return;
    }
    QXmlStreamWriter w(&f);
    w.setAutoFormatting(true);
    w.writeStartDocument();
    w.writeStartElement("fsm");
    w.writeEndElement();
    w.writeEndDocument();
}

void MainWindow::exportJson() {
    QString path = QFileDialog::getSaveFileName(this, tr("Export JSON"),
                                                "fsm.json", "JSON (*.json)");
    if (path.isEmpty()) return;
    QFile f(path);
    if (!f.open(QIODevice::WriteOnly)) {
        QMessageBox::critical(this, tr("Error"), f.errorString());
        return;
    }
    QJsonObject root;
    f.write(QJsonDocument(root).toJson(QJsonDocument::Indented));
}

void MainWindow::openSettings() {
    QDialog dlg(this);
    dlg.setWindowTitle(tr("Settings"));
    auto* form = new QFormLayout(&dlg);
    auto* autoRefresh = new QCheckBox(tr("CPU Frequency autoupdate (1 sec.)"), &dlg);
    autoRefresh->setChecked(true);
    form->addRow(autoRefresh);
    auto* buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dlg);
    form->addRow(buttons);
    connect(buttons, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);
    dlg.exec();
}

void MainWindow::openWebsite() {
    QDesktopServices::openUrl(QUrl("https://github.com/mskrasnov/FSM"));
}

void MainWindow::showAbout() {
    QMessageBox::about(this, tr("About"),
        tr("<b>FSM</b> is a Linux system profiling tool.<br>"
           "License: GPL-3.0-or-later."));
}
