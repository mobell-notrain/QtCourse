#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
// 【新增】userlist 消息里要用到 QJsonArray
#include <QJsonArray>
#include "chatclient.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void on_loginButton_clicked();

    void on_sayButton_clicked();

    void on_loginoutButton_clicked();

    void connectToServer();
    void messageReceived(const QString &sender,const QString &text);
    void jsonReceived(const QJsonObject &docObj);
    // 【修改】原来只有一个 userJoined(QString)，收到 newuser 就往列表里追加一项，
    // 无法处理“登录时一次性拿到完整名单”，也会和 userlist 重复。
    // 改成接收完整数组，清空后重建列表。
    void updateUserList(const QJsonArray &users);
    // 【删除】原来这里还声明了 userLeft(const QString &)，
    // 但它的实现已经删掉（原逻辑是错的：删的是本地用户名，不是离开的那个人）。
    // 槽函数只有声明没有定义时，moc 仍会生成对它的调用，
    // 链接阶段就会报 LNK2019 / LNK1120（MinGW 下是 undefined reference）。
    // 所以声明必须和实现一起删掉。

private:
    Ui::MainWindow *ui;
    ChatClient *m_chatClient;
};
#endif // MAINWINDOW_H
