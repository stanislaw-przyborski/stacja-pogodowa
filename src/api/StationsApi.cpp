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
    QUrl url(QString("%1/station/findAll?page=%2&size=500").arg(BASE_URL).arg(page));
    QNetworkRequest request(url);
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::NoLessSafeRedirectPolicy);

    QNetworkReply *reply = m_manager.get(request);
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

    QByteArray rawData = reply->readAll();

    // Wielowątkowość - parsowanie JSONa w osobnym wątku
    auto future = QtConcurrent::run([this, rawData, page]() {
        QJsonObject root = QJsonDocument::fromJson(rawData).object();
        QJsonArray arr = root["Lista stacji pomiarowych"].toArray();
        int totalPages = root["totalPages"].toInt();

        for (const QJsonValue &v : std::as_const(arr)) {
            QJsonObject obj = v.toObject();
            int id = obj["Identyfikator stacji"].toInt();
            QString name = obj["Nazwa stacji"].toString();
            QString city = obj["Miasto"].toObject()["Nazwa miasta"].toString();
            QString display = city.isEmpty() ? name : name + " | " + city;

            QMetaObject::invokeMethod(this, [this, id, display]() {
                emit stationAdded(id, display);
            }, Qt::QueuedConnection);
        }

        QMetaObject::invokeMethod(this, [this, page, totalPages]() {
            if (page < totalPages)
                loadPage(page + 1);
            else {
                emit loadingChanged(false);
                emit stationsLoaded();
            }
        }, Qt::QueuedConnection);
    });
}