#include "history.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QStandardPaths>
#include <QDir>
#include <QSet>
#include <QJsonParseError>
#include <QtConcurrent>

History::History(QObject *parent) : QObject(parent)
{
    QString dataDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dataDir);
    m_filePath = dataDir + "/measurements.json";
}

QJsonObject History::readDatabase()
{
    QFile file(m_filePath);
    if (!file.exists()) return {};
    if (!file.open(QIODevice::ReadOnly)) return {};

    QByteArray data = file.readAll();
    file.close();

    // Wyjątek - obsługa uszkodzonego pliku JSON
    QJsonParseError error;
    QJsonDocument doc = QJsonDocument::fromJson(data, &error);
    if (error.error != QJsonParseError::NoError) return {};

    return doc.object();
}

void History::writeDatabase(const QJsonObject &db)
{
    QFile file(m_filePath);
    if (!file.open(QIODevice::WriteOnly)) return;
    file.write(QJsonDocument(db).toJson());
    file.close();
}

void History::saveData(const QString &stationName,
                       const QString &sensorName,
                       const QVariantList &measurements)
{
    // Wielowątkowość - zapis danych w osobym wątku
    auto future = QtConcurrent::run([this, stationName, sensorName, measurements]() {
        QJsonObject db = readDatabase();
        QJsonObject station = db[stationName].toObject();
        QJsonArray existing = station[sensorName].toArray();

        QSet<QString> existingDates;
        for (const QJsonValue &v : std::as_const(existing)) {
            QJsonObject obj = v.toObject();
            existingDates.insert(obj.value("date").toString());
        }

        int added = 0;
        for (const QVariant &m : measurements) {
            QVariantMap point = m.toMap();
            QString date = point["date"].toString();
            if (!existingDates.contains(date)) {
                QJsonObject entry;
                entry["date"] = date;
                entry["value"] = point["value"].toDouble();
                existing.append(entry);
                added++;
            }
        }

        station[sensorName] = existing;
        db[stationName] = station;
        writeDatabase(db);

        int total = existing.size();
        QMetaObject::invokeMethod(this, [this, added, total]() {
            emit dataSaved(QString("Zapisano %1 nowych pomiarów (%2 łącznie)")
                               .arg(added).arg(total));
        }, Qt::QueuedConnection);
    });
}

void History::loadData(const QString &stationName,
                       const QString &sensorName)
{
    QJsonObject db = readDatabase();
    QJsonObject station = db[stationName].toObject();
    QJsonArray arr = station[sensorName].toArray();

    QVariantList measurements;
    for (const QJsonValue &v : std::as_const(arr)) {
        QJsonObject obj = v.toObject();
        QVariantMap point;
        point["date"] = obj["date"].toString();
        point["value"] = obj["value"].toDouble();
        measurements.append(point);
    }

    emit historyLoaded(sensorName, stationName, measurements);
}

QStringList History::getSavedStations()
{
    QJsonObject db = readDatabase();
    return db.keys();
}

QStringList History::getSavedSensors(const QString &stationName)
{
    QJsonObject db = readDatabase();
    QJsonObject station = db[stationName].toObject();
    return station.keys();
}