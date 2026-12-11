#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "chatserver.h"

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
    void on_startStopButton_clicked();

public:
    void loginMessage(const QString  &msg);

private:
    Ui::MainWindow *ui;
    ChatServer *m_chatServer;
};
#endif // MAINWINDOW_H
