#ifndef DATAAPI_H
#define DATAAPI_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QVariantList>

class DataApi : public QObject
{
    Q_OBJECT
public:
    explicit DataApi(QObject *parent = nullptr);
    Q_INVOKABLE void loadData(int sensorId, const QString &sensorName, const QString &stationName);

signals:
    void dataLoaded(const QString &sensorName, const QString &stationName,
                    const QString &lastValue, const QString &lastDate,
                    const QString &stats, const QVariantList &measurements);

private:
    QNetworkAccessManager m_manager;
    const QString BASE_URL = "https://api.gios.gov.pl/pjp-api/v1/rest";
    void onDataLoaded(QNetworkReply *reply, const QString &sensorName, const QString &stationName);
};

#endif
