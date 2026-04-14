#include "SensorsApi.h"
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QUrl>

SensorsApi::SensorsApi(QObject *parent) : QObject(parent) {}

void SensorsApi::loadSensors(int stationId, const QString &stationName)
{
    emit sensorsCleared();
    QUrl url(QString("%1/station/sensors/%2").arg(BASE_URL).arg(stationId));
    QNetworkRequest request(url);
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::NoLessSafeRedirectPolicy);

    QNetworkReply *reply = m_manager.get(request);
    connect(reply, &QNetworkReply::finished, this, [this, reply, stationName]() { onSensorsLoaded(reply, stationName); });
}

void SensorsApi::onSensorsLoaded(QNetworkReply *reply, const QString &stationName)
{
    reply->deleteLater();

    QJsonObject root = QJsonDocument::fromJson(reply->readAll()).object();
    QJsonArray arr = root["Lista stanowisk pomiarowych dla podanej stacji"].toArray();

    for (const QJsonValue &v : std::as_const(arr)) {
        QJsonObject obj = v.toObject();
        int id = obj["Identyfikator stanowiska"].toInt();
        QString name = obj["Wskaźnik"].toString();
        emit sensorAdded(id, name);
    }
    emit sensorsLoaded(stationName);
}
