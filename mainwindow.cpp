#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "include\MutableSet.h"
#include "include\intFuncs.h"

MainWindow::MainWindow(QWidget* parent): QMainWindow(parent), ui(new Ui::MainWindow),
                                         first(new MutableSet<int>()), second(new MutableSet<int>()) {
    ui->setupUi(this);
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::Read() {
    std::string firstText = ui->textEdit->toPlainText().toStdString();
    std::string secondText = ui->textEdit_2->toPlainText().toStdString();
    first->FromString(firstText, intFromString);
    second->FromString(secondText, intFromString);
}

void MainWindow::Write() {
    std::string resultText = first->ToString(intToString);
    ui->textEdit->setText(QString::fromStdString(resultText));
}

void MainWindow::UnionSlot() {
    Read();
    first->Union(second);
    Write();
}

void MainWindow::IntersectionSlot() {
    Read();
    first->Intersect(second);
    Write();
}

void MainWindow::DifferenceSlot() {
    Read();
    first->Difference(second);
    Write();
}
