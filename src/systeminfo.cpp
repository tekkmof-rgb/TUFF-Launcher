#include "systeminfo.h"
#include <QDesktopServices>
#include <QProcess>
#include <QUrl>
#include <QUrlQuery>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDate>
#ifdef Q_OS_WIN
#include <pdhmsg.h>
#endif
#include <cstring>
#ifdef Q_OS_WIN
#include <intrin.h>
#endif
static QString weatherText(int c){if(c==0)return "Ясно";if(c<=3)return "Переменная облачность";if(c<=48)return "Туман";if(c<=57)return "Морось";if(c<=67)return "Дождь";if(c<=77)return "Снег";if(c<=82)return "Ливень";if(c<=86)return "Снегопад";if(c>=95)return "Гроза";return "Облачно";}
SystemInfo::SystemInfo(QObject*p):QObject(p){
#ifdef Q_OS_WIN
 int info[4]{};__cpuid(info,0x80000000);if(static_cast<unsigned int>(info[0])>=0x80000004){char b[49]{};__cpuid(info,0x80000002);memcpy(b,info,16);__cpuid(info,0x80000003);memcpy(b+16,info,16);__cpuid(info,0x80000004);memcpy(b+32,info,16);m_processorName=QString::fromLocal8Bit(b).trimmed();}
 if(PdhOpenQueryW(nullptr,0,&m_gpuQuery)==ERROR_SUCCESS&&PdhAddEnglishCounterW(m_gpuQuery,L"\\GPU Engine(*)\\Utilization Percentage",0,&m_gpuCounter)!=ERROR_SUCCESS){PdhCloseQuery(m_gpuQuery);m_gpuQuery=nullptr;}
#endif
 refresh();auto*t=new QTimer(this);t->setInterval(1500);connect(t,&QTimer::timeout,this,&SystemInfo::refresh);t->start();}
SystemInfo::~SystemInfo(){
#ifdef Q_OS_WIN
 if(m_gpuQuery)PdhCloseQuery(m_gpuQuery);
#endif
}
void SystemInfo::refresh(){
#ifdef Q_OS_WIN
 FILETIME i{},k{},u{};if(GetSystemTimes(&i,&k,&u)){auto cv=[](const FILETIME&v){return(static_cast<unsigned long long>(v.dwHighDateTime)<<32)|v.dwLowDateTime;};auto a=cv(i),b=cv(k),c=cv(u);if(m_previousKernel||m_previousUser){auto total=(b-m_previousKernel)+(c-m_previousUser),di=a-m_previousIdle;if(total)m_cpuUsage=qBound(0,int(100.0*(total-di)/total),100);}m_previousIdle=a;m_previousKernel=b;m_previousUser=c;}
 MEMORYSTATUSEX mem{};mem.dwLength=sizeof(mem);if(GlobalMemoryStatusEx(&mem)){auto used=mem.ullTotalPhys-mem.ullAvailPhys;double ug=double(used)/(1024.*1024.*1024.),tg=double(mem.ullTotalPhys)/(1024.*1024.*1024.);m_memoryPercent=int(mem.dwMemoryLoad);m_memoryText=QString("%1 / %2 GB").arg(ug,0,'f',1).arg(tg,0,'f',1);}
 if(m_gpuQuery&&m_gpuCounter&&PdhCollectQueryData(m_gpuQuery)==ERROR_SUCCESS){DWORD bytes=0,count=0;auto st=PdhGetFormattedCounterArrayW(m_gpuCounter,PDH_FMT_DOUBLE,&bytes,&count,nullptr);if(st==PDH_MORE_DATA&&bytes){QByteArray buf(int(bytes),Qt::Uninitialized);auto*items=reinterpret_cast<PDH_FMT_COUNTERVALUE_ITEM_W*>(buf.data());if(PdhGetFormattedCounterArrayW(m_gpuCounter,PDH_FMT_DOUBLE,&bytes,&count,items)==ERROR_SUCCESS){double sum=0;for(DWORD n=0;n<count;++n)if(items[n].FmtValue.CStatus==PDH_CSTATUS_VALID_DATA||items[n].FmtValue.CStatus==PDH_CSTATUS_NEW_DATA)sum+=items[n].FmtValue.doubleValue;m_gpuUsage=QString::number(qBound(0,int(sum+0.5),100))+"%";}}}
#else
 m_memoryText="Доступно в Windows";
#endif
 emit refreshed();}
void SystemInfo::launchSteam(){
#ifdef Q_OS_WIN
 QProcess::startDetached("cmd",{"/c","start","","steam://open/main"});
#else
 QDesktopServices::openUrl(QUrl("https://store.steampowered.com"));
#endif
}
void SystemInfo::launchDiscord(){
#ifdef Q_OS_WIN
 QProcess::startDetached("cmd",{"/c","start","","discord://"});
#else
 QDesktopServices::openUrl(QUrl("https://discord.com/app"));
#endif
}
void SystemInfo::openYandexMusic(){QDesktopServices::openUrl(QUrl("https://music.yandex.ru/"));}
void SystemInfo::setWeatherError(const QString&m){m_weatherStatus="error";m_weatherDescription=m;emit weatherChanged();}
void SystemInfo::openWeather(const QString&city){QString c=city.trimmed();if(c.isEmpty())return;m_weatherCity=c;m_weatherStatus="loading";m_weatherDescription="Ищем город и загружаем прогноз…";emit weatherChanged();QUrl u("https://geocoding-api.open-meteo.com/v1/search");QUrlQuery q;q.addQueryItem("name",c);q.addQueryItem("count","1");q.addQueryItem("language","ru");q.addQueryItem("format","json");u.setQuery(q);QNetworkRequest req(u);req.setHeader(QNetworkRequest::UserAgentHeader,"TUFF-Launcher/0.5");auto*r=m_network.get(req);connect(r,&QNetworkReply::finished,this,[this,r,c]{auto data=r->readAll();auto err=r->error();r->deleteLater();if(err!=QNetworkReply::NoError){setWeatherError("Нет соединения с погодным сервисом");return;}auto a=QJsonDocument::fromJson(data).object().value("results").toArray();if(a.isEmpty()){setWeatherError("Город не найден. Проверь название.");return;}auto p=a.first().toObject();QString n=p.value("name").toString(c),country=p.value("country").toString();requestForecast(p.value("latitude").toDouble(),p.value("longitude").toDouble(),country.isEmpty()?n:n+", "+country);});}
void SystemInfo::requestForecast(double lat,double lon,const QString&city){QUrl u("https://api.open-meteo.com/v1/forecast");QUrlQuery q;q.addQueryItem("latitude",QString::number(lat,'f',4));q.addQueryItem("longitude",QString::number(lon,'f',4));q.addQueryItem("current","temperature_2m,relative_humidity_2m,apparent_temperature,weather_code,wind_speed_10m");q.addQueryItem("daily","weather_code,temperature_2m_max,temperature_2m_min");q.addQueryItem("timezone","auto");q.addQueryItem("forecast_days","5");u.setQuery(q);QNetworkRequest req(u);req.setHeader(QNetworkRequest::UserAgentHeader,"TUFF-Launcher/0.5");auto*r=m_network.get(req);connect(r,&QNetworkReply::finished,this,[this,r,city]{auto data=r->readAll();auto err=r->error();r->deleteLater();if(err!=QNetworkReply::NoError){setWeatherError("Не удалось получить прогноз");return;}auto root=QJsonDocument::fromJson(data).object();auto cur=root.value("current").toObject(),daily=root.value("daily").toObject();if(cur.isEmpty()){setWeatherError("Погодный сервис вернул пустой ответ");return;}m_weatherCity=city;m_weatherTemperature=QString::number(qRound(cur.value("temperature_2m").toDouble()))+"°";m_weatherFeelsLike=QString::number(qRound(cur.value("apparent_temperature").toDouble()))+"°";m_weatherDescription=weatherText(cur.value("weather_code").toInt());m_weatherHumidity=QString::number(cur.value("relative_humidity_2m").toInt())+"%";m_weatherWind=QString::number(qRound(cur.value("wind_speed_10m").toDouble()))+" км/ч";auto hi=daily.value("temperature_2m_max").toArray(),lo=daily.value("temperature_2m_min").toArray(),codes=daily.value("weather_code").toArray(),dates=daily.value("time").toArray();if(!hi.isEmpty()&&!lo.isEmpty())m_weatherHighLow=QString("↑%1°  ↓%2°").arg(qRound(hi.first().toDouble())).arg(qRound(lo.first().toDouble()));m_weatherForecast.clear();for(int i=0;i<dates.size();++i){int code=codes.at(i).toInt();QString icon=code<=3?"☀":code<=48?"☁":code<=67?"☂":"❄";QDate d=QDate::fromString(dates[i].toString(),Qt::ISODate);m_weatherForecast.append(QVariantMap{{"day",i==0?QStringLiteral("Сегодня"):d.toString("ddd")},{"icon",icon},{"high",QString::number(qRound(hi.at(i).toDouble()))+"°"},{"low",QString::number(qRound(lo.at(i).toDouble()))+"°"}});}m_weatherStatus="ready";emit weatherChanged();});}
void SystemInfo::openMap(const QString&d){Q_UNUSED(d)}
void SystemInfo::openSystemSettings(){
#ifdef Q_OS_WIN
 QProcess::startDetached("cmd",{"/c","start","","ms-settings:"});
#endif
}