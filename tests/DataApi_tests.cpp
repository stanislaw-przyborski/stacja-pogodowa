/**
 * @file DataApi_tests.cpp
 * @brief Testy jednostkowe dla klasy DataApi.
 */

#include <QtTest>
#include <QJsonArray>
#include <QJsonObject>
#include "../src/api/DataApi.h"

class TestDataApi : public QObject
{
    Q_OBJECT

private:
    DataApi api;

    // Tworzy tablicę JSON z pomiarami
    QJsonArray createMeasurements(QList<QPair<QString, double>> data)
    {
        QJsonArray arr;
        for (const auto &pair : data) {
            QJsonObject obj;
            obj["Data"] = pair.first;
            obj["Wartość"] = pair.second;
            arr.append(obj);
        }
        return arr;
    }

    // Tworzy pomiar z wartością null
    QJsonArray createWithNull(QList<QPair<QString, QJsonValue>> data)
    {
        QJsonArray arr;
        for (const auto &pair : data) {
            QJsonObject obj;
            obj["Data"] = pair.first;
            obj["Wartość"] = pair.second;
            arr.append(obj);
        }
        return arr;
    }

private slots:

    // 1. Poprawne obliczanie minimum
    void testMin()
    {
        QJsonArray arr = createMeasurements({
            {"2026-04-08 10:00:00", 300.0},
            {"2026-04-08 11:00:00", 50.0},
            {"2026-04-08 12:00:00", 200.0}
        });
        ParseResult r = api.parseData(arr);
        QVERIFY(r.stats.contains("Min: 50"));
    }

    // 2. Data wystąpienia minimum
    void testMinDate()
    {
        QJsonArray arr = createMeasurements({
            {"2026-04-08 10:00:00", 300.0},
            {"2026-04-08 11:00:00", 50.0},
            {"2026-04-08 12:00:00", 200.0}
        });
        ParseResult r = api.parseData(arr);
        QVERIFY(r.stats.contains("Min: 50 (2026-04-08 11:00:00)"));
    }

    // 3. Poprawne obliczanie maximum
    void testMax()
    {
        QJsonArray arr = createMeasurements({
            {"2026-04-08 10:00:00", 100.0},
            {"2026-04-08 11:00:00", 500.0},
            {"2026-04-08 12:00:00", 200.0}
        });
        ParseResult r = api.parseData(arr);
        QVERIFY(r.stats.contains("Max: 500"));
    }

    // 4. Data wystąpienia maximum
    void testMaxDate()
    {
        QJsonArray arr = createMeasurements({
            {"2026-04-08 10:00:00", 100.0},
            {"2026-04-08 11:00:00", 500.0},
            {"2026-04-08 12:00:00", 200.0}
        });
        ParseResult r = api.parseData(arr);
        QVERIFY(r.stats.contains("Max: 500 (2026-04-08 11:00:00)"));
    }

    // 5. Poprawne obliczanie średniej
    void testAverage()
    {
        QJsonArray arr = createMeasurements({
            {"2026-04-08 10:00:00", 100.0},
            {"2026-04-08 11:00:00", 200.0},
            {"2026-04-08 12:00:00", 300.0}
        });
        ParseResult r = api.parseData(arr);
        QVERIFY(r.stats.contains("200.00"));
    }

    // 6. Średnia z nierównych wartości
    void testAverage2()
    {
        QJsonArray arr = createMeasurements({
            {"2026-04-08 10:00:00", 10.0},
            {"2026-04-08 11:00:00", 20.0},
            {"2026-04-08 12:00:00", 30.0},
            {"2026-04-08 13:00:00", 40.0}
        });
        ParseResult r = api.parseData(arr);
        QVERIFY(r.stats.contains("25.00"));
    }

    // 7. Poprawna liczba pomiarów
    void testCount()
    {
        QJsonArray arr = createMeasurements({
            {"2026-04-08 10:00:00", 100.0},
            {"2026-04-08 11:00:00", 200.0},
            {"2026-04-08 12:00:00", 300.0},
            {"2026-04-08 13:00:00", 400.0}
        });
        ParseResult r = api.parseData(arr);
        QCOMPARE(r.measurements.size(), 4);
    }

    // 8. Pierwszy pomiar jako lastDate (najnowszy)
    void testLastDate()
    {
        QJsonArray arr = createMeasurements({
            {"2026-04-08 15:00:00", 300.0},
            {"2026-04-08 10:00:00", 100.0},
            {"2026-04-08 12:00:00", 200.0}
        });
        ParseResult r = api.parseData(arr);
        QCOMPARE(r.lastDate, QString("2026-04-08 15:00:00"));
    }

    // 9. Wartość ostatniego pomiaru
    void testLastValue()
    {
        QJsonArray arr = createMeasurements({
            {"2026-04-08 15:00:00", 314.0},
            {"2026-04-08 10:00:00", 100.0}
        });
        ParseResult r = api.parseData(arr);
        QVERIFY(r.lastValue.contains("314"));
    }

    // 10. Pomijanie pomiarów null
    void testSkipsNull()
    {
        QJsonArray arr = createWithNull({
            {"2026-04-08 10:00:00", 100.0},
            {"2026-04-08 11:00:00", QJsonValue::Null},
            {"2026-04-08 12:00:00", 200.0}
        });
        ParseResult r = api.parseData(arr);
        QVERIFY(r.success);
        QCOMPARE(r.measurements.size(), 2);
    }

    // 11. Null nie wpływa na średnią
    void testNullNotInAverage()
    {
        QJsonArray arr = createWithNull({
            {"2026-04-08 10:00:00", 100.0},
            {"2026-04-08 11:00:00", QJsonValue::Null},
            {"2026-04-08 12:00:00", 300.0}
        });
        ParseResult r = api.parseData(arr);
        QVERIFY(r.stats.contains("200.00"));
    }

    // 12. Pusta tablica
    void testEmpty()
    {
        QJsonArray arr;
        ParseResult r = api.parseData(arr);
        QVERIFY(!r.success);
        QCOMPARE(r.measurements.size(), 0);
    }

    // 13. Wszystkie pomiary null
    void testAllNull()
    {
        QJsonArray arr = createWithNull({
            {"2026-04-08 10:00:00", QJsonValue::Null},
            {"2026-04-08 11:00:00", QJsonValue::Null}
        });
        ParseResult r = api.parseData(arr);
        QVERIFY(!r.success);
    }

    // 14. Jeden pomiar
    void testSingle()
    {
        QJsonArray arr = createMeasurements({
            {"2026-04-08 10:00:00", 150.0}
        });
        ParseResult r = api.parseData(arr);
        QVERIFY(r.success);
        QCOMPARE(r.measurements.size(), 1);
        QVERIFY(r.lastValue.contains("150"));
    }

    // 15. Identyczne wartości (min == max)
    void testAllSameValues()
    {
        QJsonArray arr = createMeasurements({
            {"2026-04-08 10:00:00", 100.0},
            {"2026-04-08 11:00:00", 100.0},
            {"2026-04-08 12:00:00", 100.0}
        });
        ParseResult r = api.parseData(arr);
        QVERIFY(r.success);
        QVERIFY(r.stats.contains("Min: 100"));
        QVERIFY(r.stats.contains("Max: 100"));
        QVERIFY(r.stats.contains("100.00"));
    }

    // 16. Wartość zero (nie jest null)
    void testZeroValue()
    {
        QJsonArray arr = createMeasurements({
            {"2026-04-08 10:00:00", 0.0},
            {"2026-04-08 11:00:00", 50.0}
        });
        ParseResult r = api.parseData(arr);
        QVERIFY(r.success);
        QCOMPARE(r.measurements.size(), 2);
        QVERIFY(r.stats.contains("Min: 0"));
    }

    // 17. Ujemne wartości
    void testNegativeValues()
    {
        QJsonArray arr = createMeasurements({
            {"2026-04-08 10:00:00", -10.0},
            {"2026-04-08 11:00:00", 20.0},
            {"2026-04-08 12:00:00", -5.0}
        });
        ParseResult r = api.parseData(arr);
        QVERIFY(r.success);
        QVERIFY(r.stats.contains("Min: -10"));
        QVERIFY(r.stats.contains("Max: 20"));
    }

    // 18. Bardzo duże wartości
    void testLargeValues()
    {
        QJsonArray arr = createMeasurements({
            {"2026-04-08 10:00:00", 999999.0},
            {"2026-04-08 11:00:00", 1.0}
        });
        ParseResult r = api.parseData(arr);
        QVERIFY(r.success);
        QVERIFY(r.stats.contains("Min: 1"));
        QVERIFY(r.stats.contains("Max: 999999"));
    }

    // 19. Wartości dziesiętne
    void testDecimalValues()
    {
        QJsonArray arr = createMeasurements({
            {"2026-04-08 10:00:00", 10.5},
            {"2026-04-08 11:00:00", 20.3}
        });
        ParseResult r = api.parseData(arr);
        QVERIFY(r.success);
        QVERIFY(r.stats.contains("15.40"));
    }

    // 20. Flaga success
    void testSuccessFlag()
    {
        QJsonArray arr = createMeasurements({
            {"2026-04-08 10:00:00", 100.0},
            {"2026-04-08 11:00:00", 200.0}
        });
        ParseResult r = api.parseData(arr);
        QVERIFY(r.success);

        QJsonArray empty;
        ParseResult r2 = api.parseData(empty);
        QVERIFY(!r2.success);
    }
};

QTEST_MAIN(TestDataApi)
#include "DataApi_tests.moc"
