#ifndef HISTORY_H
#define HISTORY_H

#include <QObject>
#include <QVariantList>
#include <QJsonObject>

class History : public QObject
{
    Q_OBJECT
public:
    explicit History(QObject *parent = nullptr);

    Q_INVOKABLE void saveData(const QString &stationName,
                              const QString &sensorName,
                              const QVariantList &measurements);

    Q_INVOKABLE void loadData(const QString &stationName,
                              const QString &sensorName);

    Q_INVOKABLE QStringList getSavedStations();
    Q_INVOKABLE QStringList getSavedSensors(const QString &stationName);

signals:
    void historyLoaded(const QString &sensorName,
                       const QString &stationName,
                       const QVariantList &measurements);
    void dataSaved(const QString &message);

private:
    QString m_filePath;
    QJsonObject readDatabase();
    void writeDatabase(const QJsonObject &db);
};

#endif
