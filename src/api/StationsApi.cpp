#include "StationsApi.h"
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QUrl>

StationsApi::StationsApi(QObject *parent) : QObject(parent) {}

void StationsApi::loadStations()
{
    emit loadingChanged(true);
    loadPage(0);
}

void StationsApi::loadPage(int page)
{
    QUrl url(QString("%1/station/findAll?page=%2&size=500").arg(BASE_URL).arg(page));
    QNetworkRequest request(url);
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::NoLessSafeRedirectPolicy);

    QNetworkReply *reply = m_manager.get(request);
    connect(reply, &QNetworkReply::finished, this, [this, reply, page]() { onPageLoaded(reply, page); });
}

void StationsApi::onPageLoaded(QNetworkReply *reply, int page)
{
    reply->deleteLater();

    QJsonObject root = QJsonDocument::fromJson(reply->readAll()).object();
    QJsonArray arr = root["Lista stacji pomiarowych"].toArray();
    int totalPages = root["totalPages"].toInt();

    for (const QJsonValue &v : std::as_const(arr)) {
        QJsonObject obj = v.toObject();
        int id = obj["Identyfikator stacji"].toInt();
        QString name = obj["Nazwa stacji"].toString();
        QString city = obj["Miasto"].toObject()["Nazwa miasta"].toString();
        QString display = city.isEmpty() ? name : name + " | " + city;

        emit stationAdded(id, display);
    }

    if (page < totalPages)
        loadPage(page + 1);
    else {
        emit loadingChanged(false);
        emit stationsLoaded();
    }
}
