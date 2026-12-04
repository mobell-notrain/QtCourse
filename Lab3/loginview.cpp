#include "loginview.h"
#include "ui_loginview.h"
#include "idatabase.h"

LoginView::LoginView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::LoginView)
{
    ui->setupUi(this);
}

LoginView::~LoginView()
{
    delete ui;
}

void LoginView::on_btSignin_clicked()
{
    const QString status =
        IDatabase::getInstance().userLogin(ui->inputUserName->text(),ui->inputUserPassword->text());

    // 【新增】把登录结果统一打出来：loginOK / worngPassword / WrongUserName 三种情况都有日志。
    // 原来这里只处理 loginOK，另外两种既不打印也不发信号，界面上完全静默。
    qDebug() << "login status:" << status;

    if(status == "loginOK")
        emit loginSuccess();
}

