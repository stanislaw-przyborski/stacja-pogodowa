/**
 * @file HistoryPage.qml
 */

import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

/**
 * @brief Strona odczytu danych historycznych z lokalnej bazy JSON.
 */

Item {
    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 20
        spacing: 20

        Label {
            text: "Dane historyczne"
            font.pixelSize: 24
            font.bold: true
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 15
            Label { text: "Stacja:"; font.pixelSize: 18 }
            ComboBox {
                id: stationCombo
                Layout.fillWidth: true
                font.pixelSize: 16
                model: []
                onCurrentTextChanged: {
                    if (currentText !== "") {
                        sensorCombo.model = history.getSavedSensors(currentText)
                    }
                }
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 15
            Label { text: "Czujnik:"; font.pixelSize: 18 }
            ComboBox {
                id: sensorCombo
                Layout.fillWidth: true
                font.pixelSize: 16
                model: []
            }

            Button {
                text: "Wczytaj"
                font.pixelSize: 16
                onClicked: {
                    if (stationCombo.currentText !== "" && sensorCombo.currentText !== "") {
                        history.loadData(stationCombo.currentText, sensorCombo.currentText)
                        tabBar.currentIndex = 2
                    }
                }
            }
        }

        Item { Layout.fillHeight: true }
    }

    /**
     * @brief Odświeża listę stacji w ComboBoxie z lokalnej bazy.
     */
    function refreshList() {
        stationCombo.model = history.getSavedStations()
    }

    Connections {
        target: history
        function onDataSaved(message) {
            refreshList()
        }
    }

    Connections {
        target: tabBar
        function onCurrentIndexChanged() {
            if (tabBar.currentIndex === 3) {
                refreshList()
            }
        }
    }

    Component.onCompleted: {
        refreshList()
    }
}
