#include "SensorsApi.h"
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QUrl>
#include <QtConcurrent>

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

    // Wyjątek - brak połączenia z serwerem
    if (reply->error() != QNetworkReply::NoError) {
        emit errorOccurred("Nie udało się pobrać czujników. Sprawdź połączenie.");
        emit sensorsLoaded(stationName);
        return;
    }

    QByteArray rawData = reply->readAll();

    // Wielowątkowość - parsowanie JSONa w osobnym wątku
    auto future = QtConcurrent::run([this, rawData, stationName]() {
        QJsonObject root = QJsonDocument::fromJson(rawData).object();
        QJsonArray arr = root["Lista stanowisk pomiarowych dla podanej stacji"].toArray();

        for (const QJsonValue &v : std::as_const(arr)) {
            QJsonObject obj = v.toObject();
            int id = obj["Identyfikator stanowiska"].toInt();
            QString name = obj["Wskaźnik"].toString();

            QMetaObject::invokeMethod(this, [this, id, name]() {
                emit sensorAdded(id, name);
            }, Qt::QueuedConnection);
        }

        QMetaObject::invokeMethod(this, [this, stationName]() {
            emit sensorsLoaded(stationName);
        }, Qt::QueuedConnection);
    });
}