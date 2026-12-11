#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QHostAddress>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->stackedWidget->setCurrentWidget(ui->LoginPage);
    m_chatClient = new ChatClient(this);

    connect(m_chatClient, &ChatClient::connected, this, &MainWindow::connectToServer);
    connect(m_chatClient, &ChatClient::messageReceived, this, &MainWindow::messageReceived);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_loginButton_clicked()
{
    m_chatClient->connectToServer(QHostAddress(ui->serverEdit->text()), 1967);
}

void MainWindow::on_sayButton_clicked()
{
    const QString text = ui->sayLineEdit->text().trimmed();
    if (!text.isEmpty()) {
        m_chatClient->sendMessage(text);
        ui->sayLineEdit->clear();
        ui->sayLineEdit->setFocus();
    }
}

void MainWindow::on_loginoutButton_clicked()
{
    ui->stackedWidget->setCurrentWidget(ui->LoginPage);
}

void MainWindow::connectToServer()
{
    ui->stackedWidget->setCurrentWidget(ui->chatPage);
    m_chatClient->sendMessage(ui->usernameEdit->text(), "login");
}

void MainWindow::messageReceived(const QString &raw)
{
    ui->roomTextEdit->append(raw);
}
