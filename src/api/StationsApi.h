/**
 * @file StationsApi.h
 * @brief Plik nagłówkowy klasy StationsAPi definiujący mechanizm pobierania stacji pomiarowych z API GIOŚ.
 */

#ifndef STATIONSAPI_H
#define STATIONSAPI_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>

/**
 * @brief Klasa odpowiedzialna za pobieranie listy stacji pomiarowych z API GIOŚ.
 *
 * Komunikuje się z REST API GIOŚ,
 * pobiera listę stacji pomiarowych z obsługą paginacji
 * i parsuje odpowiedź JSON w osobnym wątku (QtConcurrent).
 */
class StationsApi : public QObject
{
    Q_OBJECT
public:
    /**
     * @brief Konstruktor klasy StationsApi.
     * @param parent Wskaźnik na obiekt rodzica.
     */
    explicit StationsApi(QObject *parent = nullptr);

    /**
     * @brief Rozpoczyna pobieranie listy stacji pomiarowych z API.
     *
     * Wywołuje loadPage(0) i emituje stationAdded() dla każdej stacji.
     * Po zakończeniu emituje stationsLoaded().
     */
    Q_INVOKABLE void loadStations();

signals:
    /**
     * @brief Emitowany gdy pobrano dane jednej stacji.
     * @param id Identyfikator stacji.
     * @param name Nazwa stacji z miastem.
     */
    void stationAdded(int id, const QString &name);

    /** @brief Emitowany gdy wszystkie stacje zostały pobrane. */
    void stationsLoaded();

    /**
     * @brief Emitowany gdy zmienia się stan ładowania.
     * @param loading True gdy trwa pobieranie, false gdy zakończone.
     */
    void loadingChanged(bool loading);

    /**
     * @brief Emitowany gdy wystąpi błąd połączenia z serwerem.
     * @param message Treść komunikatu błędu.
     */
    void errorOccurred(const QString &message);

private:
    QNetworkAccessManager m_manager; ///< Manager do wysyłania zapytań HTTP.
    const QString BASE_URL = "https://api.gios.gov.pl/pjp-api/v1/rest"; ///< Bazowy URL API GIOŚ.

    /**
     * @brief Pobiera jedną stronę listy stacji z API.
     * @param page Numer strony (od 0).
     */
    void loadPage(int page);

    /**
     * @brief Przetwarza odpowiedź z API. Parsuje JSON w osobnym wątku (QtConcurrent::run).
     * @param reply Odpowiedź HTTP z serwera.
     * @param page Numer strony której dotyczy odpowiedź.
     */
    void onPageLoaded(QNetworkReply *reply, int page);
};

#endif