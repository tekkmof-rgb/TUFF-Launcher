#pragma once
#include <QObject>
#include <QString>
#include <QTimer>

class SystemInfo final : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString cpuLabel READ cpuLabel CONSTANT)
    Q_PROPERTY(QString memoryLabel READ memoryLabel NOTIFY refreshed)
    Q_PROPERTY(int memoryPercent READ memoryPercent NOTIFY refreshed)
    Q_PROPERTY(QString platformLabel READ platformLabel CONSTANT)

public:
    explicit SystemInfo(QObject *parent = nullptr);
    QString cpuLabel() const;
    QString memoryLabel() const;
    int memoryPercent() const;
    QString platformLabel() const;

    Q_INVOKABLE void launchSteam();
    Q_INVOKABLE void launchDiscord();
    Q_INVOKABLE void openSystemSettings();

signals:
    void refreshed();

private slots:
    void refresh();

private:
    QString m_memoryLabel{"—"};
    int m_memoryPercent{0};
};
