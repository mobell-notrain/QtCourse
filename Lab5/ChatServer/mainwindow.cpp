#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_startStopButton_clicked()
{
    // 第 2 步只做界面反馈，还没有真正监听
    if (ui->startStopButton->text() == QStringLiteral("启动服务器")) {
        ui->startStopButton->setText("停止服务器");
        loginMessage("服务器已经启动（界面演示）");
    } else {
        ui->startStopButton->setText("启动服务器");
        loginMessage("服务器已停止（界面演示）");
    }
}

void MainWindow::loginMessage(const QString &msg)
{
    ui->logEditor->appendPlainText(msg);
}
