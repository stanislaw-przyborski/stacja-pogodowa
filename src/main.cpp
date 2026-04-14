#include <QApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "api/StationsApi.h"
#include "api/SensorsApi.h"
#include "api/DataApi.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QQmlApplicationEngine engine;

    StationsApi stationsApi;
    SensorsApi sensorsApi;
    DataApi dataApi;

    engine.rootContext()->setContextProperty("stationsApi", &stationsApi);
    engine.rootContext()->setContextProperty("sensorsApi", &sensorsApi);
    engine.rootContext()->setContextProperty("dataApi", &dataApi);

    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);

    engine.loadFromModule("Stacja_pogodowa", "Main");

    return QCoreApplication::exec();
}
