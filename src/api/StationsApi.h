#ifndef STATIONSAPI_H
#define STATIONSAPI_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>

class StationsApi : public QObject
{
    Q_OBJECT
public:
    explicit StationsApi(QObject *parent = nullptr);
    Q_INVOKABLE void loadStations();

signals:
    void stationAdded(int id, const QString &name);
    void stationsLoaded();
    void loadingChanged(bool loading);
    void errorOccurred(const QString &message);

private:
    QNetworkAccessManager m_manager;
    const QString BASE_URL = "https://api.gios.gov.pl/pjp-api/v1/rest";

    void loadPage(int page);
    void onPageLoaded(QNetworkReply *reply, int page);
};

#endif