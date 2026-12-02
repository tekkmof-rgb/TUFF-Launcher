#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickStyle>
#include <QStandardPaths>
#include <QDir>
#include <QFile>
#include <QDateTime>
#include <QTextStream>
#include <QMutex>
#include <QMutexLocker>
#include <QtWebEngineQuick>
#include "systeminfo.h"

static QFile g_logFile;
static QMutex g_logMutex;

static void tuffMessageHandler(QtMsgType type, const QMessageLogContext &context, const QString &message)
{
    QMutexLocker locker(&g_logMutex);
    if (g_logFile.isOpen()) {
        QTextStream out(&g_logFile);
        const char *level = type == QtDebugMsg ? "DEBUG" :
                            type == QtInfoMsg ? "INFO" :
                            type == QtWarningMsg ? "WARNING" :
                            type == QtCriticalMsg ? "CRITICAL" : "FATAL";
        out << QDateTime::currentDateTime().toString(Qt::ISODateWithMs)
            << " [" << level << "] " << message;
        if (context.file) out << " (" << context.file << ":" << context.line << ")";
        out << Qt::endl;
        out.flush();
    }
    if (type == QtFatalMsg) abort();
}

int main(int argc, char *argv[])
{
    // WebEngine must initialize shared OpenGL contexts before QGuiApplication.
    QCoreApplication::setAttribute(Qt::AA_ShareOpenGLContexts);
    QtWebEngineQuick::initialize();
    QGuiApplication app(argc, argv);
    QGuiApplication::setApplicationName(QStringLiteral("TUFF Launcher"));
    QGuiApplication::setOrganizationName(QStringLiteral("TUFF"));
    QGuiApplication::setApplicationVersion(QStringLiteral("0.5.0"));

    const QString logDir = QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation);
    QDir().mkpath(logDir);
    g_logFile.setFileName(logDir + QStringLiteral("/startup.log"));
    g_logFile.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text);
    qInstallMessageHandler(tuffMessageHandler);

    qInfo() << "TUFF startup";
    QQuickStyle::setStyle(QStringLiteral("Basic"));

    SystemInfo systemInfo;
    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty(QStringLiteral("systemInfo"), &systemInfo);
    QObject::connect(&engine, &QQmlApplicationEngine::warnings, &app,
                     [](const QList<QQmlError> &warnings) {
        for (const auto &warning : warnings) qWarning().noquote() << warning.toString();
    });
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreationFailed,
                     &app, [] {
        qCritical() << "QML root object creation failed";
        QCoreApplication::exit(EXIT_FAILURE);
    }, Qt::QueuedConnection);
    engine.loadFromModule("TUFF", "Main");
    if (engine.rootObjects().isEmpty()) {
        qCritical() << "No root QML objects after loadFromModule(TUFF, Main)";
        return EXIT_FAILURE;
    }
    qInfo() << "TUFF window created successfully";
    return app.exec();
}
