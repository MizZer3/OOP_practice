#include "mainwindow.h"

#include <QApplication>
#include <QFile>
#include <QTextStream>
#include <QDateTime>
#include <QMutex>
#include <exception>

namespace {
QMutex logMutex;

void customMessageHandler(QtMsgType type, const QMessageLogContext &context, const QString &msg)
{
    QMutexLocker locker(&logMutex);

    QFile logFile("logfile.txt");
    if (!logFile.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text))
        return;

    QTextStream stream(&logFile);
    QString level;
    switch (type) {
    case QtInfoMsg:
        level = "Info";
        break;
    case QtDebugMsg:
        level = "Debug";
        break;
    case QtWarningMsg:
        level = "Warning";
        break;
    case QtCriticalMsg:
        level = "Critical";
        break;
    case QtFatalMsg:
        level = "Fatal";
        break;
    }

    stream << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss")
           << " [" << level << "] " << msg
           << " (" << (context.file ? context.file : "") << ":" << context.line << ")\n";

    logFile.close();

    if (type == QtFatalMsg)
        abort();
}
}

int main(int argc, char *argv[])
{
    qInstallMessageHandler(customMessageHandler);

    QApplication a(argc, argv);
    qInfo() << "Application started";

    try {
        MainWindow w;
        w.show();
        return QApplication::exec();
    } catch (const std::exception &e) {
        qCritical() << "Unhandled exception in main:" << e.what();
        return 1;
    } catch (...) {
        qFatal("Unknown fatal error in main");
    }
}
