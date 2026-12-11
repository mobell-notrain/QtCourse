#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QHostAddress>
#include <QJsonValue>
#include <QJsonObject>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->stackedWidget->setCurrentWidget(ui->LoginPage);
    m_chatClient = new ChatClient(this);

    connect(m_chatClient,&ChatClient::connected,this,&MainWindow::connectToServer);
    //connect(m_chatClient,&ChatClient::messageReceived,this,&MainWindow::messageReceived);
    connect(m_chatClient,&ChatClient::jsonReceived,this,&MainWindow::jsonReceived);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_loginButton_clicked()
{
    m_chatClient->connectToServer(QHostAddress(ui->serverEdit->text()),1967);
}


void MainWindow::on_sayButton_clicked()
{
    const QString text = ui->sayLineEdit->text().trimmed();
    if (!text.isEmpty()) {
        m_chatClient->sendMessage(text);
        // 【修改】原来发送后没有清空输入框，内容一直留在里面。
        // 发送成功后清空并重新聚焦，方便继续输入。
        ui->sayLineEdit->clear();
        ui->sayLineEdit->setFocus();
    }
}


void MainWindow::on_loginoutButton_clicked()
{
    // 【修改】注销时先真正断开连接：服务器收到 disconnected 后会把这个人从 m_clients
    // 移除并广播新的 userlist，其他人的用户栏才会同步去掉自己。
    // 本地直接清空列表，避免下次登录前还残留旧名单。
    m_chatClient->disconnectFromServer();
    ui->userListWidget->clear();
    ui->stackedWidget->setCurrentWidget(ui->LoginPage);
}

void MainWindow::connectToServer()
{
    ui->stackedWidget->setCurrentWidget(ui->chatPage);
    m_chatClient->sendMessage(ui->usernameEdit->text(),"login");
}

void MainWindow::messageReceived(const QString &sender,const QString &text)
{
    ui->roomTextEdit->append(QString("%1  : %2").arg(sender).arg(text));
}

void MainWindow::jsonReceived(const QJsonObject &docObj)
{
    const QJsonValue typeVal = docObj.value("type");
    if (typeVal.isNull() || !typeVal.isString())
        return;
    if (typeVal.toString().compare("message", Qt::CaseInsensitive) == 0) {
        const QJsonValue textVal = docObj.value("text");
        const QJsonValue senderVal = docObj.value("sender");

        if (textVal.isNull() || !textVal.isString())
            return;

        if (senderVal.isNull() || !senderVal.isString())
            return;

        messageReceived(senderVal.toString(),textVal.toString());

    }else if(typeVal.toString().compare("userlist",Qt::CaseInsensitive)==0){
        // 【新增】服务器发来的完整用户列表：清空后重建。
        // 这样刚登录的人也能一次看到“自己 + 之前已在线的人”，
        // 老用户也会随着新用户登录而刷新。
        updateUserList(docObj.value("users").toArray());

    }else if(typeVal.toString().compare("newuser",Qt::CaseInsensitive)==0){
        const QJsonValue usernameVal = docObj.value("username");
        if(usernameVal.isNull()||!usernameVal.isString())
            return;

        // 【修改】原来在这里直接往用户列表追加一项，会和 userlist 重复；
        // 现在 newuser 只在聊天区写一条系统提示，列表统一由 userlist 维护。
        ui->roomTextEdit->append(QString("%1 加入了聊天室").arg(usernameVal.toString()));

    }else if(typeVal.toString().compare("userdisconnected",Qt::CaseInsensitive)==0){
        const QJsonValue usernameVal = docObj.value("username");
        if(usernameVal.isNull()||!usernameVal.isString())
            return;
        // 【修改】这里原来又判断了一次 newuser，还调用 userLeft() 去删“本地用户名”的条目，
        // 删的根本不是离开的那个人。现在列表统一由服务器广播的 userlist 刷新，
        // 这里只在聊天区写一条提示即可。
        ui->roomTextEdit->append(QString("%1 离开了聊天室").arg(usernameVal.toString()));
    }
}

void MainWindow::updateUserList(const QJsonArray &users)
{
    ui->userListWidget->clear();
    for (const QJsonValue &value : users) {
        if (value.isString())
            ui->userListWidget->addItem(value.toString());
    }
}

