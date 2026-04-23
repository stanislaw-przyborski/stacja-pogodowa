/**
 * @file Main.qml
 */

import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

/**
 * @brief Główne okno aplikacji z zakładkami nawigacji.
 */

ApplicationWindow {
    visible: true
    width: 1000
    height: 700
    title: "Stacja pogodowa"

    header: TabBar {
        id: tabBar
        TabButton { text: "Stacje" }
        TabButton { text: "Czujniki" }
        TabButton { text: "Dane" }
        TabButton { text: "Historia" }
    }

    StackLayout {
        anchors.fill: parent
        currentIndex: tabBar.currentIndex

        StationsPage {}
        SensorsPage {}
        DataPage {}
        HistoryPage {}
    }
}
