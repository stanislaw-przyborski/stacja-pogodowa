/**
 * @file SensorsPage.qml
 */

import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

/**
 * @brief Strona wyboru czujnika dla wybranej stacji.
 */

Item {
    /** @brief Nazwa aktualnie wybranej stacji. */
    property string currentStation: ""

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 10

        Label {
            id: headerLabel
            text: "Wybierz stację w zakładce Stacje"
            font.pixelSize: 18
            font.bold: true
        }

        Label {
            id: errorLabel
            text: ""
            color: "red"
            font.pixelSize: 18
            wrapMode: Text.Wrap
            Layout.fillWidth: true
            visible: text !== ""
        }

        ListView {
            id: sensorsList
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            model: ListModel { id: sensorsModel }

            delegate: Rectangle {
                width: sensorsList.width
                height: 40
                color: mouseArea.containsMouse ? "#3a3a3a" : "transparent"
                radius: 4

                Label {
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.left: parent.left
                    anchors.margins: 10
                    text: (index + 1) + ". " + sensorName
                    font.pixelSize: 16
                }

                MouseArea {
                    id: mouseArea
                    anchors.fill: parent
                    hoverEnabled: true
                    onClicked: {
                        dataApi.loadData(sensorId, sensorName, currentStation)
                        tabBar.currentIndex = 2
                    }
                }
            }
        }
    }

    Connections {
        target: sensorsApi

        function onSensorsCleared() {
            sensorsModel.clear()
            errorLabel.text = ""
        }

        function onSensorAdded(id, name) {
            sensorsModel.append({ sensorId: id, sensorName: name })
        }

        function onSensorsLoaded(stationName) {
            currentStation = stationName
            headerLabel.text = "Czujniki w stacji: " + stationName
        }

        function onErrorOccurred(message) {
            errorLabel.text = message
        }
    }
}
