/**
 * @file history.h
 * @brief Plik nagłówkowy klasy History definiujący mechanizm zapisu i odczytu bazy JSON.
 */

#ifndef HISTORY_H
#define HISTORY_H

#include <QObject>
#include <QVariantList>
#include <QJsonObject>

/**
 * @brief Klasa odpowiedzialna za zapis i odczyt danych pomiarowych z lokalnej bazy JSON.
 *
 * Dane przechowywane są w pliku measurements.json.
 * Zapis danych wykonywany jest w osobnym wątku (QtConcurrent).
 */
class History : public QObject
{
    Q_OBJECT
public:
    /**
     * @brief Konstruktor — inicjalizuje obiekt i ustala lokalizację zapisu dla pliku measurements.json.
     * @param parent Wskaźnik na obiekt rodzica.
     */
    explicit History(QObject *parent = nullptr);

    /**
     * @brief Zapisuje dane pomiarowe do lokalnej bazy JSON.
     * @param stationName Nazwa stacji pomiarowej.
     * @param sensorName Nazwa czujnika.
     * @param measurements Lista pomiarów.
     */
    Q_INVOKABLE void saveData(const QString &stationName,
                              const QString &sensorName,
                              const QVariantList &measurements);

    /**
     * @brief Wczytuje dane pomiarowe z lokalnej bazy JSON.
     * @param stationName Nazwa stacji pomiarowej.
     * @param sensorName Nazwa czujnika.
     */
    Q_INVOKABLE void loadData(const QString &stationName,
                              const QString &sensorName);

    /**
     * @brief Zwraca listę nazw stacji zapisanych w bazie.
     * @return Lista nazw stacji.
     */
    Q_INVOKABLE QStringList getSavedStations();

    /**
     * @brief Zwraca listę nazw czujników zapisanych dla danej stacji.
     * @param stationName Nazwa stacji.
     * @return Lista nazw czujników.
     */
    Q_INVOKABLE QStringList getSavedSensors(const QString &stationName);

signals:
    /**
     * @brief Emitowany po wczytaniu danych historycznych z bazy.
     * @param sensorName Nazwa czujnika.
     * @param stationName Nazwa stacji.
     * @param measurements Lista pomiarów.
     */
    void historyLoaded(const QString &sensorName,
                       const QString &stationName,
                       const QVariantList &measurements);

    /**
     * @brief Emitowany po zapisaniu danych do bazy.
     * @param message Komunikat o wyniku zapisu.
     */
    void dataSaved(const QString &message);

private:
    QString m_filePath; ///< Ścieżka do pliku measurements.json.

    /**
     * @brief Czyta plik JSON z dysku. Obsługuje uszkodzony JSON.
     * @return Zawartość bazy danych jako QJsonObject.
     */
    QJsonObject readDatabase();

    /**
     * @brief Zapisuje obiekt JSON na dysk.
     * @param db Obiekt JSON do zapisania.
     */
    void writeDatabase(const QJsonObject &db);
};

#endif