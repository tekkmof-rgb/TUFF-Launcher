#pragma once
#include <QObject>
#include <QString>
#include <QTimer>
#include <QVariantList>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#ifdef Q_OS_WIN
#include <windows.h>
#include <pdh.h>
#include <pdhmsg.h>
#endif
class SystemInfo final:public QObject{
 Q_OBJECT
 Q_PROPERTY(int cpuUsage READ cpuUsage NOTIFY refreshed)
 Q_PROPERTY(int memoryPercent READ memoryPercent NOTIFY refreshed)
 Q_PROPERTY(QString memoryText READ memoryText NOTIFY refreshed)
 Q_PROPERTY(QString cpuTemperature READ cpuTemperature NOTIFY refreshed)
 Q_PROPERTY(QString gpuUsage READ gpuUsage NOTIFY refreshed)
 Q_PROPERTY(QString gpuTemperature READ gpuTemperature NOTIFY refreshed)
 Q_PROPERTY(QString processorName READ processorName CONSTANT)
 Q_PROPERTY(QString osName READ osName CONSTANT)
 Q_PROPERTY(QString weatherCity READ weatherCity NOTIFY weatherChanged)
 Q_PROPERTY(QString weatherTemperature READ weatherTemperature NOTIFY weatherChanged)
 Q_PROPERTY(QString weatherFeelsLike READ weatherFeelsLike NOTIFY weatherChanged)
 Q_PROPERTY(QString weatherDescription READ weatherDescription NOTIFY weatherChanged)
 Q_PROPERTY(QString weatherHumidity READ weatherHumidity NOTIFY weatherChanged)
 Q_PROPERTY(QString weatherWind READ weatherWind NOTIFY weatherChanged)
 Q_PROPERTY(QString weatherHighLow READ weatherHighLow NOTIFY weatherChanged)
 Q_PROPERTY(QString weatherStatus READ weatherStatus NOTIFY weatherChanged)
 Q_PROPERTY(QVariantList weatherForecast READ weatherForecast NOTIFY weatherChanged)
public:
 explicit SystemInfo(QObject*p=nullptr);~SystemInfo()override;
 int cpuUsage()const{return m_cpuUsage;}int memoryPercent()const{return m_memoryPercent;}
 QString memoryText()const{return m_memoryText;}QString cpuTemperature()const{return m_cpuTemperature;}
 QString gpuUsage()const{return m_gpuUsage;}QString gpuTemperature()const{return m_gpuTemperature;}
 QString processorName()const{return m_processorName;}QString osName()const{return m_osName;}
 QString weatherCity()const{return m_weatherCity;}QString weatherTemperature()const{return m_weatherTemperature;}
 QString weatherFeelsLike()const{return m_weatherFeelsLike;}QString weatherDescription()const{return m_weatherDescription;}
 QString weatherHumidity()const{return m_weatherHumidity;}QString weatherWind()const{return m_weatherWind;}
 QString weatherHighLow()const{return m_weatherHighLow;}QString weatherStatus()const{return m_weatherStatus;}
 QVariantList weatherForecast()const{return m_weatherForecast;}
 Q_INVOKABLE void launchSteam();Q_INVOKABLE void launchDiscord();Q_INVOKABLE void openYandexMusic();
 Q_INVOKABLE void openWeather(const QString&);Q_INVOKABLE void openMap(const QString&);Q_INVOKABLE void openSystemSettings();
signals:void refreshed();void weatherChanged();
private slots:void refresh();
private:void requestForecast(double,double,const QString&);void setWeatherError(const QString&);
 int m_cpuUsage{0},m_memoryPercent{0};
 QString m_memoryText{"Считывание…"},m_cpuTemperature{"Нет датчика"},m_gpuUsage{"—"},m_gpuTemperature{"Нет датчика"},m_processorName{"Процессор Windows"},m_osName{"Windows 10 / 11"};
 QString m_weatherCity,m_weatherTemperature{"—°"},m_weatherFeelsLike{"—"},m_weatherDescription{"Введи город, чтобы получить прогноз"},m_weatherHumidity{"—"},m_weatherWind{"—"},m_weatherHighLow{"—"},m_weatherStatus{"idle"};
 QVariantList m_weatherForecast;QNetworkAccessManager m_network;
#ifdef Q_OS_WIN
 unsigned long long m_previousIdle{0},m_previousKernel{0},m_previousUser{0};PDH_HQUERY m_gpuQuery{nullptr};PDH_HCOUNTER m_gpuCounter{nullptr};
#endif
};