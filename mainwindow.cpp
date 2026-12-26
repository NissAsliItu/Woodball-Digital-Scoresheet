#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "scoresheetwindow.h"
#include "riwayatwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    connect(ui->btnScoresheet, &QPushButton::clicked, this, &MainWindow::bukaScoresheetWindow);
    connect(ui->btnRiwayat, &QPushButton::clicked, this, &MainWindow::bukaRiwayatWindow);
}

MainWindow::~MainWindow()
{
    delete ui;
    delete scoresheetWin;
    delete riwayatWin;
}

void MainWindow::bukaHomeWindow(){
    this->show();
    if(scoresheetWin) scoresheetWin->hide();
    if(riwayatWin) riwayatWin->hide();
}

void MainWindow::bukaScoresheetWindow(){
    if(!scoresheetWin){
        scoresheetWin = new ScoresheetWindow();
        connect(scoresheetWin, &ScoresheetWindow::toRiwayat, this, &MainWindow::bukaRiwayatWindow);
        connect(scoresheetWin, &ScoresheetWindow::toHome, this, &MainWindow::bukaHomeWindow);
    }
    this->hide();
    if(riwayatWin) riwayatWin->hide();
    scoresheetWin->show();
}

void MainWindow::bukaRiwayatWindow(){
    if(!riwayatWin){
        riwayatWin = new RiwayatWindow();
        connect(riwayatWin, &RiwayatWindow::toScoresheet, this, &MainWindow::bukaScoresheetWindow);
        connect(riwayatWin, &RiwayatWindow::toHome, this, &MainWindow::bukaHomeWindow);
    }
    this ->hide();
    if(scoresheetWin) scoresheetWin->hide();
    riwayatWin->show();
}