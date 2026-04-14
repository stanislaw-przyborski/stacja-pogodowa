######################################################################################################

Stacja Pogodowa

Aplikacja służąca do monitorowania jakości powietrza w Polsce na podstawie danych API z GIOŚ.

######################################################################################################

Funkcjonalności:
- Wyświetlanie listy stacji pomiarowych w Polsce i możliwość jej filtrowania za pomocą wyszukiwarki
- Wyświetlanie listy czujników dla danej stacji pomiarowej
- Wyświetlenie danych dla danej stacji i czujnika
- Analiza danych: ostatnia wartość, wartość minimalna, maksymalna i średnia
- Wyświetlenie danych w formie wykresu

######################################################################################################

Struktura projektu:
src/
    main.cpp
    api/
        StationsApi.h
        StationsApi.cpp
        SensorsApi.h
        SensorsApi.cpp
        DataApi.h
        DataApi.cpp
qml/
    Main.qml
    StationsPage.qml
    SensorsPage.qml
    DataPage.qml

######################################################################################################

Źródło danych: 

API GIOŚ : https://powietrze.gios.gov.pl/pjp/content/api

######################################################################################################

Historia wersji:

v1: Pobieranie danych z API oraz wyświetlanie danych w formie statystyk i wykresu

######################################################################################################

Autor: Stanisław Przyborski


