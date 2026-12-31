#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "include/ISet.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow: public QMainWindow {
    Q_OBJECT
private:
    Ui::MainWindow* ui;
    ISet<int>* first;
    ISet<int>* second;

    void Read();
    void Write();
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;
public slots:
    void UnionSlot();
    void IntersectionSlot();
    void DifferenceSlot();
};

#endif // MAINWINDOW_H
