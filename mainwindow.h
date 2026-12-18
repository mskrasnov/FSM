#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "ferrix-lib/utils.h"
#include <QMainWindow>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;
};
#endif // MAINWINDOW_H
