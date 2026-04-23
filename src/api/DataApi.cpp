/**
 * @file DataApi.cpp
 * @brief Implementacja klasy DataApi — pobieranie danych pomiarowych z API GIOŚ.
 */

#include "DataApi.h"
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QUrl>

DataApi::DataApi(QObject *parent) : QObject(parent) {}

void DataApi::loadData(int sensorId, const QString &sensorName, const QString &stationName)
{
    // Budowanie URL do zapytania
    QUrl url(QString("%1/data/getData/%2").arg(BASE_URL).arg(sensorId));
    QNetworkRequest request(url);
    // Pozwól na automatyczne przekierowania
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::NoLessSafeRedirectPolicy);

    // Wyślij GET request
    QNetworkReply *reply = m_manager.get(request);
    // Gdy przyjdzie odpowiedź wywołuje onPageLoaded
    connect(reply, &QNetworkReply::finished, this, [this, reply, sensorName, stationName]() {
        onDataLoaded(reply, sensorName, stationName);
    });
}

ParseResult DataApi::parseData(const QJsonArray &arr)
{
    ParseResult result;
    result.success = false;

    if (arr.isEmpty()) return result;

    // Zmienne do statystyk
    double minVal = 1e9, maxVal = -1e9, sum = 0;
    int count = 0;
    QString minDate, maxDate;

    // Przejdź po wszystkich pomiarach
    for (const QJsonValue &v : std::as_const(arr)) {
        QJsonObject obj = v.toObject();
        QString date = obj["Data"].toString();
        // Pomiń puste pomiary (null = awaria czujnika)
        if (obj["Wartość"].isNull()) continue;
        double val = obj["Wartość"].toDouble();

        // Zbierz pomiary do listy (do wykresu i zapisu danych)
        QVariantMap point;
        point["date"] = date;
        point["value"] = val;
        result.measurements.append(point);

        // Ustal dane do statystyk
        if (val < minVal) { minVal = val; minDate = date; }
        if (val > maxVal) { maxVal = val; maxDate = date; }
        sum += val;
        count++;
        if (count == 1) {
            result.lastValue = QString::number(val);
            result.lastDate = date;
        }
    }

    // Jeśli wszystkie pomiary były null = brak danych
    if (count == 0) return result;

    // Budowanie tekstu statystyk
    result.stats = QString("Min: %1 (%2)\nMax: %3 (%4)\nŚrednia: %5 µg/m³")
                       .arg(minVal).arg(minDate)
                       .arg(maxVal).arg(maxDate)
                       .arg(sum / count, 0, 'f', 2);

    // Dodanie jednostki
    result.lastValue += " µg/m³";
    // Jeśli wszystko się udało = true
    result.success = true;
    return result;
}

void DataApi::onDataLoaded(QNetworkReply *reply, const QString &sensorName, const QString &stationName)
{
    reply->deleteLater();

    // Wyjątek - brak połączenia z serwerem
    if (reply->error() != QNetworkReply::NoError) {
        int code = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        if (code == 400) {
            emit dataLoaded(sensorName, stationName, "Brak danych dla tego czujnika", "", "", {});
        } else {
            emit dataLoaded(sensorName, stationName, "Błąd połączenia: " + reply->errorString(), "", "", {});
        }
        return;
    }

    // Zamień JSON na obiekt
    QJsonObject root = QJsonDocument::fromJson(reply->readAll()).object();
    QJsonArray arr = root["Lista danych pomiarowych"].toArray();

    // Wyciągnij dane i oblicz statystyki
    ParseResult result = parseData(arr);

    // Jeśli jest pusta tablica lub same null wyświetl brak danych
    if (!result.success) {
        emit dataLoaded(sensorName, stationName, "Brak danych", "", "", {});
        return;
    }

    emit dataLoaded(sensorName, stationName, result.lastValue, result.lastDate, result.stats, result.measurements);
}
