/**
 * @file SensorsApi.h
 * @brief Plik nagłówkowy klasy SensorsApi definiujący mechanizm pobierania pobierania danych z API GIOŚ i ich analizowania.
 */

#ifndef SENSORSAPI_H
#define SENSORSAPI_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>

/**
 * @brief Klasa odpowiedzialna za pobieranie listy czujników dla wybranej stacji z API GIOŚ.
 *
 * Dla wybranej stacji pomiarowej pobiera listę dostępnych czujników
 * i parsuje odpowiedź JSON w osobnym wątku (QtConcurrent).
 */
class SensorsApi : public QObject
{
    Q_OBJECT
public:
    /**
     * @brief Konstruktor klasy SensorsApi.
     * @param parent Wskaźnik na obiekt rodzica.
     */
    explicit SensorsApi(QObject *parent = nullptr);

    /**
     * @brief Pobiera listę czujników dla podanej stacji.
     * @param stationId Identyfikator stacji pomiarowej.
     * @param stationName Nazwa stacji.
     */
    Q_INVOKABLE void loadSensors(int stationId, const QString &stationName);

signals:
    /** @brief Emitowany przed załadowaniem nowych czujników. */
    void sensorsCleared();

    /**
     * @brief Emitowany gdy pobrano dane jednego czujnika.
     * @param id Identyfikator stanowiska pomiarowego.
     * @param name Nazwa mierzonego wskaźnika (np. "PM10").
     */
    void sensorAdded(int id, const QString &name);

    /**
     * @brief Emitowany gdy wszystkie czujniki zostały pobrane.
     * @param stationName Nazwa stacji.
     */
    void sensorsLoaded(const QString &stationName);

    /**
     * @brief Emitowany gdy wystąpi błąd połączenia.
     * @param message Treść komunikatu błędu.
     */
    void errorOccurred(const QString &message);

private:
    QNetworkAccessManager m_manager; ///< Manager do wysyłania zapytań HTTP.
    const QString BASE_URL = "https://api.gios.gov.pl/pjp-api/v1/rest"; ///< Bazowy URL API GIOŚ.

    /**
     * @brief Przetwarza odpowiedź z API. Parsuje JSON w osobnym wątku (QtConcurrent::run).
     * @param reply Odpowiedź HTTP z serwera.
     * @param stationName Nazwa stacji.
     */
    void onSensorsLoaded(QNetworkReply *reply, const QString &stationName);
};

#endif