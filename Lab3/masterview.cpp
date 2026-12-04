#include "masterview.h"
#include "./ui_masterview.h"
#include <QDebug>
#include "idatabase.h"

MasterView::MasterView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MasterView)
{
    ui->setupUi(this);

    goLoginView();

    IDatabase::getInstance();
}

MasterView::~MasterView()
{
    delete ui;
}

void MasterView::goLoginView()
{
    qDebug() << "goLoginView";
    loginView = new LoginView(this);
    pushWidgetToStackView(loginView);

    connect(loginView,SIGNAL(loginSuccess()),this,SLOT(goWelcomeView()));
}

void MasterView::goWelcomeView()
{
    qDebug() << "goWelcomeView";
    welcomeView = new WelcomeView(this);
    pushWidgetToStackView(welcomeView);

    connect(welcomeView, &WelcomeView::goDoctorView, this, &MasterView::goDoctorView);
    connect(welcomeView, &WelcomeView::goDepartmentView, this, &MasterView::goDepartmentView);
    connect(welcomeView, &WelcomeView::goPatientView, this, &MasterView::goPatientView);
}


void MasterView::goDoctorView()
{
    qDebug() << "goDoctorView";
    doctorView = new DoctorView(this);
    pushWidgetToStackView(doctorView);
}

void MasterView::goDepartmentView()
{
    qDebug() << "goDepartmentView";
    departmentView = new DepartmentView(this);
    pushWidgetToStackView(departmentView);
}

void MasterView::goPatientEditView(int rowNo)
{
    qDebug() << "goPatientEditView";
    patientEditView = new PatientEditView(this,rowNo);
    pushWidgetToStackView(patientEditView);

    // 【新增】PatientEditView 里点了“保存”会 emit goPreviousView()，
    // 原来没有连到这里的槽，所以保存后页面不会退回列表（看起来像没反应）。
    connect(patientEditView, &PatientEditView::goPreviousView,
            this, &MasterView::goPreviousView);
}

void MasterView::goPatientView()
{
    qDebug() << "goPatientView";
    patientView = new PatientView(this);
    pushWidgetToStackView(patientView);

    connect(patientView, SIGNAL(goPatientEditView(int)),this,SLOT(goPatientEditView(int)));
}

void MasterView::goPreviousView()
{
    int count = ui->stackedWidget->count();
    if(count > 1){
        ui->stackedWidget->setCurrentIndex(count - 2);
        ui->labelTitle->setText(ui->stackedWidget->currentWidget()->windowTitle());

        QWidget *widget = ui->stackedWidget->widget(count - 1);
        ui->stackedWidget->removeWidget(widget);
        // 【修改】原来是 delete widget;
        // 而“保存”是由 PatientEditView 自己的按钮触发的，
        // 信号槽是直接调用，在它发信号的当口把发送者 delete 掉属于未定义行为。
        // 改成 deleteLater()，等这次事件处理完再销毁。
        widget->deleteLater();
    }
}

void MasterView::pushWidgetToStackView(QWidget *widget)
{
    ui->stackedWidget->addWidget(widget);

    int count = ui->stackedWidget->count();
    ui->stackedWidget->setCurrentIndex(count - 1);
    ui->labelTitle->setText(widget->windowTitle());
}

void MasterView::on_btBack_clicked()
{
    goPreviousView();
}


void MasterView::on_stackedWidget_currentChanged(int arg1)
{
    Q_UNUSED(arg1);

    // 【修改】原来先按 "count > 1" 点亮返回键，再按窗口标题判断注销键。
    // 问题：注销时 on_btLogout_clicked() -> goPreviousView() 是"先 setCurrentIndex(上一页)、
    // 再 removeWidget(欢迎页)"，触发 currentChanged 的那一刻欢迎页还在栈里（count 仍是 2），
    // 于是 btBack 被设成可用；紧接着删除页面不会再触发一次 currentChanged，
    // 状态就停在"可点"，看起来就是注销回到登录页后返回键又亮了。
    // 现在改成只看当前页面的类型：登录页两个都禁用；欢迎页只有注销可用；
    // 其它管理页面只有返回可用，跟栈里还剩下几页无关。
    QWidget *current = ui->stackedWidget->currentWidget();
    if (current == nullptr) {
        ui->btBack->setEnabled(false);
        ui->btLogout->setEnabled(false);
        return;
    }

    const bool isLogin = qobject_cast<LoginView *>(current) != nullptr;
    const bool isWelcome = qobject_cast<WelcomeView *>(current) != nullptr;

    ui->btBack->setEnabled(!isLogin && !isWelcome);
    ui->btLogout->setEnabled(isWelcome);
}


void MasterView::on_btLogout_clicked()
{
    goPreviousView();
}

