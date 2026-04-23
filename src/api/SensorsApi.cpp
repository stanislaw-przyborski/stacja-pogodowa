/**
 * @file SensorsApi.cpp
 * @brief Implementacja klasy SensorsApi — pobieranie czujników z API GIOŚ.
 */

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
    // Budowanie URL do zapytania
    QUrl url(QString("%1/station/sensors/%2").arg(BASE_URL).arg(stationId));
    QNetworkRequest request(url);
    // Pozwól na automatyczne przekierowania
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::NoLessSafeRedirectPolicy);

    // Wyślij GET request
    QNetworkReply *reply = m_manager.get(request);
    // Gdy przyjdzie odpowiedź wywołuje onSensorsLoaded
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

    // Odbiera surowe dane (JSON) w głównym wątku
    QByteArray rawData = reply->readAll();

    // Wielowątkowość - parsowanie JSONa w osobnym wątku
    auto future = QtConcurrent::run([this, rawData, stationName]() {
        // Początek 2 wątku
        // Zamiana tekstu JSON na obiekt
        QJsonObject root = QJsonDocument::fromJson(rawData).object();
        // Wyciągnij tablice czujników
        QJsonArray arr = root["Lista stanowisk pomiarowych dla podanej stacji"].toArray();

        // Wyciągnięcie danych dla każdego czujnika
        for (const QJsonValue &v : std::as_const(arr)) {
            QJsonObject obj = v.toObject();
            int id = obj["Identyfikator stanowiska"].toInt();
            QString name = obj["Wskaźnik"].toString();

            // Powrót do 1 wątku, żeby wyemitować sygnał do QML
            QMetaObject::invokeMethod(this, [this, id, name]() {
                emit sensorAdded(id, name);
            }, Qt::QueuedConnection);
        }

        // Wyemituj do QML, że czujniki zostały załadowane
        QMetaObject::invokeMethod(this, [this, stationName]() {
            emit sensorsLoaded(stationName);
        }, Qt::QueuedConnection);
        // Koniec 2 wątku
    });
}