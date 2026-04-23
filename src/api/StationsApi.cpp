/**
 * @file StationsApi.cpp
 * @brief Implementacja klasy StationsApi — pobieranie stacji z API GIOŚ.
 */

#include "StationsApi.h"
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QUrl>
#include <QtConcurrent>

StationsApi::StationsApi(QObject *parent) : QObject(parent) {}

void StationsApi::loadStations()
{
    emit loadingChanged(true);
    loadPage(0);
}

void StationsApi::loadPage(int page)
{
    // Budowanie URL do zapytania
    QUrl url(QString("%1/station/findAll?page=%2&size=500").arg(BASE_URL).arg(page));
    QNetworkRequest request(url);
    // Pozwól na automatyczne przekierowania
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::NoLessSafeRedirectPolicy);

    // Wyślij GET request
    QNetworkReply *reply = m_manager.get(request);
    // Gdy przyjdzie odpowiedź wywołuje onPageLoaded
    connect(reply, &QNetworkReply::finished, this, [this, reply, page]() { onPageLoaded(reply, page); });
}

void StationsApi::onPageLoaded(QNetworkReply *reply, int page)
{
    reply->deleteLater();

    // Wyjątek - brak połączenia z serwerem
    if (reply->error() != QNetworkReply::NoError) {
        emit loadingChanged(false);
        emit errorOccurred("Błąd połączenia z serwerem. Sprawdź połączenie z Internetem lub skorzystaj z danych historycznych.");
        return;
    }

    // Odbiera surowe dane (JSON) w głównym wątku
    QByteArray rawData = reply->readAll();

    // Wielowątkowość - parsowanie JSONa w osobnym wątku
    auto future = QtConcurrent::run([this, rawData, page]() {
        // Początek 2 wątku
        // Zamiana tekstu JSON na obiekt
        QJsonObject root = QJsonDocument::fromJson(rawData).object();
        // Wyciągnij tablicę stacji
        QJsonArray arr = root["Lista stacji pomiarowych"].toArray();
        // Ilość stron
        int totalPages = root["totalPages"].toInt();

        // Wyciągnięcie danych dla każdej stacji
        for (const QJsonValue &v : std::as_const(arr)) {
            QJsonObject obj = v.toObject();
            int id = obj["Identyfikator stacji"].toInt();
            QString name = obj["Nazwa stacji"].toString();
            QString city = obj["Miasto"].toObject()["Nazwa miasta"].toString();
            // Złożenie danych dla danej stacji
            QString display = city.isEmpty() ? name : name + " | " + city;

            // Powrót do 1 wątku, żeby wyemitować sygnał do QML
            QMetaObject::invokeMethod(this, [this, id, display]() {
                emit stationAdded(id, display);
            }, Qt::QueuedConnection); // Wykonaj w głownym wątku
        }

        // Po przetworzeniu całej strony przejdź na następną
        QMetaObject::invokeMethod(this, [this, page, totalPages]() {
            if (page < totalPages)
                loadPage(page + 1);
            else {
                emit loadingChanged(false); // Koniec ładowania
                emit stationsLoaded(); // Wszystkie stacje gotowe
            }
        }, Qt::QueuedConnection);
        // Koniec 2 wątku
    });
}