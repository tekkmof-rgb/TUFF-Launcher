#include "systeminfo.h"
#include <QDesktopServices>
#include <QUrl>
#include <QProcess>
#include <QOperatingSystemVersion>

#ifdef Q_OS_WIN
#  define NOMINMAX
#  include <windows.h>
#endif

SystemInfo::SystemInfo(QObject *parent) : QObject(parent)
{
    refresh();
    auto *timer = new QTimer(this);
    timer->setInterval(1800);
    connect(timer, &QTimer::timeout, this, &SystemInfo::refresh);
    timer->start();
}

QString SystemInfo::cpuLabel() const
{
#ifdef Q_OS_WIN
    return QStringLiteral("WINDOWS SYSTEM");
#else
    return QOperatingSystemVersion::current().name();
#endif
}

QString SystemInfo::memoryLabel() const { return m_memoryLabel; }
int SystemInfo::memoryPercent() const { return m_memoryPercent; }

QString SystemInfo::platformLabel() const
{
    return QStringLiteral("TUFF CORE  /  C++20");
}

void SystemInfo::refresh()
{
#ifdef Q_OS_WIN
    MEMORYSTATUSEX state{};
    state.dwLength = sizeof(state);
    if (GlobalMemoryStatusEx(&state)) {
        const auto used = state.ullTotalPhys - state.ullAvailPhys;
        const double usedGb = double(used) / (1024.0 * 1024.0 * 1024.0);
        const double totalGb = double(state.ullTotalPhys) / (1024.0 * 1024.0 * 1024.0);
        m_memoryPercent = int(state.dwMemoryLoad);
        m_memoryLabel = QString("%1 / %2 GB")
            .arg(usedGb, 0, 'f', 1).arg(totalGb, 0, 'f', 1);
    }
#else
    m_memoryLabel = QStringLiteral("AVAILABLE ON WINDOWS");
    m_memoryPercent = 0;
#endif
    emit refreshed();
}

void SystemInfo::launchSteam()
{
#ifdef Q_OS_WIN
    QProcess::startDetached("cmd", {"/c", "start", "", "steam://open/main"});
#else
    QDesktopServices::openUrl(QUrl("https://store.steampowered.com"));
#endif
}

void SystemInfo::launchDiscord()
{
#ifdef Q_OS_WIN
    QProcess::startDetached("cmd", {"/c", "start", "", "discord://"});
#else
    QDesktopServices::openUrl(QUrl("https://discord.com/app"));
#endif
}

void SystemInfo::openSystemSettings()
{
#ifdef Q_OS_WIN
    QProcess::startDetached("cmd", {"/c", "start", "", "ms-settings:"});
#endif
}
