#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->stackedWidget->setCurrentWidget(ui->LoginPage);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_loginButton_clicked()
{
    ui->stackedWidget->setCurrentWidget(ui->chatPage);
}

void MainWindow::on_sayButton_clicked()
{
    const QString text = ui->sayLineEdit->text().trimmed();
    if (!text.isEmpty()) {
        ui->roomTextEdit->append("我 : " + text);
        ui->sayLineEdit->clear();
        ui->sayLineEdit->setFocus();
    }
}

void MainWindow::on_loginoutButton_clicked()
{
    ui->stackedWidget->setCurrentWidget(ui->LoginPage);
}
