#include "DataApi.h"
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QUrl>

DataApi::DataApi(QObject *parent) : QObject(parent) {}

void DataApi::loadData(int sensorId, const QString &sensorName, const QString &stationName)
{
    QUrl url(QString("%1/data/getData/%2").arg(BASE_URL).arg(sensorId));
    QNetworkRequest request(url);
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::NoLessSafeRedirectPolicy);

    QNetworkReply *reply = m_manager.get(request);
    connect(reply, &QNetworkReply::finished, this, [this, reply, sensorName, stationName]() {
        onDataLoaded(reply, sensorName, stationName);
    });
}

void DataApi::onDataLoaded(QNetworkReply *reply, const QString &sensorName, const QString &stationName)
{
    reply->deleteLater();

    QJsonObject root = QJsonDocument::fromJson(reply->readAll()).object();
    QJsonArray arr = root["Lista danych pomiarowych"].toArray();

    if (arr.isEmpty()) {
        emit dataLoaded(sensorName, stationName, "Brak danych", "", "", {});
        return;
    }

    QVariantList measurements;
    double minVal = 1e9, maxVal = -1e9, sum = 0;
    int count = 0;
    QString lastVal, lastDate;
    QString minDate, maxDate;
    QString maxDateFound = "";

    for (const QJsonValue &v : std::as_const(arr)) {
        QJsonObject obj = v.toObject();
        QString date = obj["Data"].toString();
        if (obj["Wartość"].isNull()) continue;

        double val = obj["Wartość"].toDouble();

        QVariantMap point;
        point["date"] = date;
        point["value"] = val;
        measurements.append(point);

        if (val < minVal) { minVal = val; minDate = date; }
        if (val > maxVal) { maxVal = val; maxDate = date; }
        sum += val;
        count++;
        if (maxDateFound == "" || date > maxDateFound) {
            maxDateFound = date;
            lastVal = QString::number(val);
            lastDate = date;
        }
    }

    if (count == 0) {
        emit dataLoaded(sensorName, stationName, "Brak danych", "", "", {});
        return;
    }

    QString stats = QString("Min: %1 (%2)\nMax: %3 (%4)\nŚrednia: %5 µg/m³")
                        .arg(minVal).arg(minDate)
                        .arg(maxVal).arg(maxDate)
                        .arg(sum / count, 0, 'f', 2);

    emit dataLoaded(sensorName, stationName, lastVal + " µg/m³", lastDate, stats, measurements);
}
