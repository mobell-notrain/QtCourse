#include "masterview.h"
#include "idatabase.h"   // 【修改】引入数据库单例

#include <QApplication>
#include <QDateTime>
#include <QFile>
#include <QStringConverter>
#include <QTextStream>

// 【新增】统一的消息处理器
// 背景：本工程在 CMake 里设置了 WIN32_EXECUTABLE TRUE，程序是 GUI 子系统、没有控制台。
// 这种情况下 Qt 默认把 qDebug/qInfo 送到 Windows 的 OutputDebugString，
// 只有挂着调试器时才有人接收，所以 Qt Creator 的“应用程序输出”里看不到。
// 处理办法：换成自己的消息处理器，把同一条日志同时写到
//   1) stderr —— Qt Creator 运行/调试时会把子进程的 stderr 显示在“应用程序输出”
//   2) exe 同目录的 app.log —— 直接双击运行时也能事后查
static void appMessageHandler(QtMsgType type, const QMessageLogContext &context, const QString &msg)
{
    Q_UNUSED(context);

    const char *level = "INFO";
    switch (type) {
    case QtDebugMsg:    level = "DEBUG";    break;
    case QtInfoMsg:     level = "INFO";     break;
    case QtWarningMsg:  level = "WARNING";  break;
    case QtCriticalMsg: level = "CRITICAL"; break;
    case QtFatalMsg:    level = "FATAL";    break;
    }

    const QString text = QString("[%1] %2: %3")
            .arg(QDateTime::currentDateTime().toString(QStringLiteral("HH:mm:ss.zzz")),
                 QString::fromLatin1(level), msg);

    // 1) 写到 stderr
    QTextStream err(stderr);
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    err.setEncoding(QStringConverter::Utf8);
#else
    err.setCodec("UTF-8");
#endif
    err << text << '\n';
    err.flush();

    // 2) 追加到 exe 同目录的 app.log
    QFile logFile(QCoreApplication::applicationDirPath() + QStringLiteral("/app.log"));
    if (logFile.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)) {
        QTextStream out(&logFile);
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
        out.setEncoding(QStringConverter::Utf8);
#else
        out.setCodec("UTF-8");
#endif
        out << text << '\n';
    }
}

int main(int argc, char *argv[])
{
    // 【新增】让 Qt 在安装处理器之前产生的日志也走 stderr，而不是 OutputDebugString
    qputenv("QT_FORCE_STDERR_LOGGING", "1");

    QApplication a(argc, argv);

    // 【新增】安装上面这个处理器，之后所有 qDebug/qInfo/qWarning 都会同时进
    // “应用程序输出”和 app.log
    qInstallMessageHandler(appMessageHandler);

    // 【修改】原来没有任何地方调用 IDatabase::getInstance()，
    // 单例的构造函数不会执行，ininDatabase() 也就从来没跑过，数据库根本没打开。
    // 程序启动时先取一次单例，建立并打开数据库连接（失败会打印到应用程序输出）。
    IDatabase::getInstance();

    MasterView w;
    w.show();
    return QApplication::exec();
}
