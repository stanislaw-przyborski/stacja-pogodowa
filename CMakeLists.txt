cmake_minimum_required(VERSION 3.16)

project(Stacja_pogodowa VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick Network Charts Widgets Concurrent)

qt_standard_project_setup(REQUIRES 6.10)

qt_add_executable(appStacja_pogodowa
    src/main.cpp
    src/api/StationsApi.h
    src/api/StationsApi.cpp
    src/api/SensorsApi.h
    src/api/SensorsApi.cpp
    src/api/DataApi.h
    src/api/DataApi.cpp
    src/database/history.h
    src/database/history.cpp
)

qt_add_qml_module(appStacja_pogodowa
    URI Stacja_pogodowa
    QML_FILES
        qml/Main.qml
        qml/StationsPage.qml
        qml/SensorsPage.qml
        qml/DataPage.qml
        qml/HistoryPage.qml
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(appStacja_pogodowa PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appStacja_pogodowa
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appStacja_pogodowa
    PRIVATE Qt6::Quick Qt6::Network Qt6::Charts Qt6::Widgets Qt6::Concurrent
)

install(TARGETS appStacja_pogodowa
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

find_package(Qt6 REQUIRED COMPONENTS Test)
enable_testing()

qt_add_executable(tests
    tests/DataApi_tests.cpp
    src/api/DataApi.h
    src/api/DataApi.cpp
)

target_link_libraries(tests
    PRIVATE Qt6::Test Qt6::Network
)

add_test(NAME tests COMMAND tests)