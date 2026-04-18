#ifndef SENSORSAPI_H
#define SENSORSAPI_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>

class SensorsApi : public QObject
{
    Q_OBJECT
public:
    explicit SensorsApi(QObject *parent = nullptr);
    Q_INVOKABLE void loadSensors(int stationId, const QString &stationName);

signals:
    void sensorsCleared();
    void sensorAdded(int id, const QString &name);
    void sensorsLoaded(const QString &stationName);
    void errorOccurred(const QString &message);

private:
    QNetworkAccessManager m_manager;
    const QString BASE_URL = "https://api.gios.gov.pl/pjp-api/v1/rest";
    void onSensorsLoaded(QNetworkReply *reply, const QString &stationName);
};

#endif