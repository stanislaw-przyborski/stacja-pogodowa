/**
 * @file DataApi.h
 * @brief Plik nagłówkowy klasy DataApi definiujący mechanizm pobierania sensorów dla danej stacji z API GIOŚ.
 */

#ifndef DATAAPI_H
#define DATAAPI_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QVariantList>
#include <QJsonArray>

/**
 * @brief Struktura przechowująca wyniki parsowania danych pomiarowych.
 */
struct ParseResult {
    QString lastValue;          ///< Ostatnia zmierzona wartość.
    QString lastDate;           ///< Data ostatniego pomiaru.
    QString stats;              ///< Statystyki: min, max, średnia.
    QVariantList measurements;  ///< Lista pomiarów [{date, value}, ...].
    bool success;               ///< Czy parsowanie się powiodło.
};

/**
 * @brief Klasa odpowiedzialna za pobieranie danych pomiarowych z API GIOŚ.
 */
class DataApi : public QObject
{
    Q_OBJECT
public:
    /**
     * @brief Konstruktor klasy DataApi.
     * @param parent Wskaźnik na obiekt rodzica.
     */
    explicit DataApi(QObject *parent = nullptr);

    /**
     * @brief Pobiera dane pomiarowe dla podanego czujnika.
     * @param sensorId Identyfikator stanowiska pomiarowego.
     * @param sensorName Nazwa mierzonego wskaźnika.
     * @param stationName Nazwa stacji pomiarowej.
     */
    Q_INVOKABLE void loadData(int sensorId, const QString &sensorName, const QString &stationName);

    /**
     * @brief Parsuje tablicę JSON z danymi pomiarowymi i oblicza statystyki.
     * @param arr Tablica JSON z pomiarami.
     * @return Struktura ParseResult z wynikami.
     */
    ParseResult parseData(const QJsonArray &arr);

signals:
    /**
     * @brief Emitowany gdy dane pomiarowe zostały przetworzone.
     * @param sensorName Nazwa czujnika.
     * @param stationName Nazwa stacji.
     * @param lastValue Ostatnia zmierzona wartość.
     * @param lastDate Data ostatniego pomiaru.
     * @param stats Statystyki: min, max, średnia.
     * @param measurements Lista pomiarów.
     */
    void dataLoaded(const QString &sensorName, const QString &stationName,
                    const QString &lastValue, const QString &lastDate,
                    const QString &stats, const QVariantList &measurements);

private:
    QNetworkAccessManager m_manager; ///< Manager do wysyłania zapytań HTTP.
    const QString BASE_URL = "https://api.gios.gov.pl/pjp-api/v1/rest"; ///< Bazowy URL API GIOŚ.

    /**
     * @brief Przetwarza odpowiedź z API. Parsuje pomiary i oblicza statystyki.
     * @param reply Odpowiedź HTTP z serwera.
     * @param sensorName Nazwa czujnika.
     * @param stationName Nazwa stacji.
     */
    void onDataLoaded(QNetworkReply *reply, const QString &sensorName, const QString &stationName);
};

#endif
