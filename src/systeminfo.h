#pragma once
#include <QObject>
#include <QString>
#include <QTimer>

class SystemInfo final : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int cpuUsage READ cpuUsage NOTIFY refreshed)
    Q_PROPERTY(int memoryPercent READ memoryPercent NOTIFY refreshed)
    Q_PROPERTY(QString memoryText READ memoryText NOTIFY refreshed)
    Q_PROPERTY(QString cpuTemperature READ cpuTemperature NOTIFY refreshed)
    Q_PROPERTY(QString gpuUsage READ gpuUsage NOTIFY refreshed)
    Q_PROPERTY(QString gpuTemperature READ gpuTemperature NOTIFY refreshed)
    Q_PROPERTY(QString processorName READ processorName CONSTANT)
    Q_PROPERTY(QString osName READ osName CONSTANT)

public:
    explicit SystemInfo(QObject *parent = nullptr);
    int cpuUsage() const { return m_cpuUsage; }
    int memoryPercent() const { return m_memoryPercent; }
    QString memoryText() const { return m_memoryText; }
    QString cpuTemperature() const { return m_cpuTemperature; }
    QString gpuUsage() const { return m_gpuUsage; }
    QString gpuTemperature() const { return m_gpuTemperature; }
    QString processorName() const { return m_processorName; }
    QString osName() const { return m_osName; }

    Q_INVOKABLE void launchSteam();
    Q_INVOKABLE void launchDiscord();
    Q_INVOKABLE void openYandexMusic();
    Q_INVOKABLE void openWeather(const QString &city);
    Q_INVOKABLE void openMap(const QString &destination);
    Q_INVOKABLE void openSystemSettings();

signals:
    void refreshed();

private slots:
    void refresh();

private:
    int m_cpuUsage{0};
    int m_memoryPercent{0};
    QString m_memoryText{QStringLiteral("Считывание…")};
    QString m_cpuTemperature{QStringLiteral("Нет датчика")};
    QString m_gpuUsage{QStringLiteral("—")};
    QString m_gpuTemperature{QStringLiteral("Нет датчика")};
    QString m_processorName{QStringLiteral("Процессор Windows")};
    QString m_osName{QStringLiteral("Windows 10 / 11")};
#ifdef Q_OS_WIN
    unsigned long long m_previousIdle{0}, m_previousKernel{0}, m_previousUser{0};
#endif
};
