#pragma once

#include <QMainWindow>
#include <QTreeWidget>
#include <QStackedWidget>
#include <QLabel>
#include <QToolBar>
#include <QVector>

#include "page.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void onTreeSelectionChanged();
    void refreshCurrent();
    void exportHtml();
    void exportXml();
    void exportJson();
    void openSettings();
    void openWebsite();
    void showAbout();
    void onPageError(const QString& msg);

private:
    void buildMenu();
    void buildToolbar();
    void buildSidebar();
    void buildPages();
    void buildStatusBar();

    QTreeWidget*    tree_       = nullptr;
    QStackedWidget* stack_      = nullptr;
    QToolBar*       toolbar_    = nullptr;
    QLabel*         statusPage_ = nullptr;
    QLabel*         statusCopy_ = nullptr;

    QVector<Page*> pages_;
    int currentPage_ = -1;
};
