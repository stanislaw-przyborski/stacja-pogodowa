#include "history.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QStandardPaths>
#include <QDir>
#include <QSet>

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

    QJsonObject obj = QJsonDocument::fromJson(file.readAll()).object();
    file.close();
    return obj;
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

    emit dataSaved(QString("Zapisano %1 nowych pomiarów (%2 łącznie)")
                       .arg(added).arg(existing.size()));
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
