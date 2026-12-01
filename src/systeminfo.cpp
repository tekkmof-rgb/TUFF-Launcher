#include "systeminfo.h"
#include <QDesktopServices>
#include <QProcess>
#include <QUrl>
#include <cstring>
#ifdef Q_OS_WIN
#  include <windows.h>
#  include <intrin.h>
#endif

SystemInfo::SystemInfo(QObject *parent) : QObject(parent)
{
#ifdef Q_OS_WIN
    int cpuInfo[4]{};
    __cpuid(cpuInfo, 0x80000000);
    if (static_cast<unsigned int>(cpuInfo[0]) >= 0x80000004) {
        char brand[49]{};
        __cpuid(cpuInfo, 0x80000002); memcpy(brand, cpuInfo, 16);
        __cpuid(cpuInfo, 0x80000003); memcpy(brand + 16, cpuInfo, 16);
        __cpuid(cpuInfo, 0x80000004); memcpy(brand + 32, cpuInfo, 16);
        m_processorName = QString::fromLocal8Bit(brand).trimmed();
    }
#endif
    refresh();
    auto *timer = new QTimer(this);
    timer->setInterval(1500);
    connect(timer, &QTimer::timeout, this, &SystemInfo::refresh);
    timer->start();
}

void SystemInfo::refresh()
{
#ifdef Q_OS_WIN
    FILETIME idle{}, kernel{}, user{};
    if (GetSystemTimes(&idle, &kernel, &user)) {
        auto to64 = [](const FILETIME &v) {
            return (static_cast<unsigned long long>(v.dwHighDateTime) << 32) | v.dwLowDateTime;
        };
        const auto i = to64(idle), k = to64(kernel), u = to64(user);
        if (m_previousKernel || m_previousUser) {
            const auto total = (k - m_previousKernel) + (u - m_previousUser);
            const auto idleDelta = i - m_previousIdle;
            if (total) m_cpuUsage = qBound(0, int(100.0 * (total - idleDelta) / total), 100);
        }
        m_previousIdle = i; m_previousKernel = k; m_previousUser = u;
    }
    MEMORYSTATUSEX mem{}; mem.dwLength = sizeof(mem);
    if (GlobalMemoryStatusEx(&mem)) {
        const auto used = mem.ullTotalPhys - mem.ullAvailPhys;
        const double usedGb = double(used) / (1024.0 * 1024.0 * 1024.0);
        const double totalGb = double(mem.ullTotalPhys) / (1024.0 * 1024.0 * 1024.0);
        m_memoryPercent = int(mem.dwMemoryLoad);
        m_memoryText = QString("%1 / %2 GB").arg(usedGb, 0, 'f', 1).arg(totalGb, 0, 'f', 1);
    }
#else
    m_memoryText = QStringLiteral("Доступно в Windows");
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
void SystemInfo::openYandexMusic()
{
    QDesktopServices::openUrl(QUrl("https://music.yandex.ru/"));
}
void SystemInfo::openWeather(const QString &city)
{
    const auto encoded = QString::fromLatin1(QUrl::toPercentEncoding(city.trimmed()));
    QDesktopServices::openUrl(QUrl("https://www.google.com/search?q=weather+" + encoded));
}
void SystemInfo::openMap(const QString &destination)
{
    const auto encoded = QString::fromLatin1(QUrl::toPercentEncoding(destination.trimmed()));
    QDesktopServices::openUrl(QUrl("https://www.google.com/maps/dir/?api=1&destination=" + encoded));
}
void SystemInfo::openSystemSettings()
{
#ifdef Q_OS_WIN
    QProcess::startDetached("cmd", {"/c", "start", "", "ms-settings:"});
#endif
}
