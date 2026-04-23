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
- Możliwość zapisu danych w pliku JSON
- Odczyt historycznych danych z pliku JSON
- Możliwość filtrowania historycznych danych po zakresie dat
- Filtrowanie aktualnych danych (wszystkie pomiary, ostatnie 6h i ostatnie 12h)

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
    database/
        history.h
        history.cpp
        
qml/
    Main.qml
    StationsPage.qml
    SensorsPage.qml
    DataPage.qml
    HistoryPage.qml

tests/
    DataApi_tests.cpp

######################################################################################################

Źródło danych: 

API GIOŚ : https://powietrze.gios.gov.pl/pjp/content/api

######################################################################################################

Historia wersji:

v1: Pobieranie danych z API oraz wyświetlanie danych w formie statystyk i wykresu

v2: Dodano możliwość zapisu danych w pliku JSON oraz zakładkę "historia" umożliwiającą odczyt 
archiwalnych danych i możliwość ich filtrowania po zakresie dat

v3: Dodano obsługę wyjątków (błędy połączenia, uszkodzony plik JSON, pomiary NULL) i wielowątkowość (parsowanie danych za pomocą biblioteki QtConcurrent)

v4: Dodano dokumentację Doxygen oraz testy jednostkowe


######################################################################################################

Autor: Stanisław Przyborski


