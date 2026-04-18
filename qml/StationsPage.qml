import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    property var allStations: []

    function filterStations() {
        stationsModel.clear()
        var query = searchField.text.toLowerCase()
        for (var i = 0; i < allStations.length; i++) {
            if (query === "" || allStations[i].name.toLowerCase().includes(query)) {
                stationsModel.append({
                    stationId: allStations[i].id,
                    stationName: allStations[i].name
                })
            }
        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 10

        RowLayout {
            Layout.fillWidth: true
            TextField {
                id: searchField
                placeholderText: "Wpisz nazwę miasta"
                Layout.fillWidth: true
                onTextChanged: filterStations()
            }
        }

        Label {
            id: errorLabel
            text: ""
            color: "red"
            font.pixelSize: 18
            wrapMode: Text.Wrap
            Layout.fillWidth: true
        }

        ListView {
            id: stationsList
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            model: ListModel { id: stationsModel }
            ScrollBar.vertical: ScrollBar {
                active: true
            }

            delegate: Rectangle {
                width: stationsList.width
                height: 40
                color: mouseArea.containsMouse ? "#3a3a3a" : "transparent"
                radius: 4

                Label {
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.left: parent.left
                    anchors.margins: 10
                    text: (index + 1) + ". " + stationName
                    font.pixelSize: 16
                }

                MouseArea {
                    id: mouseArea
                    anchors.fill: parent
                    hoverEnabled: true
                    onClicked: {
                        sensorsApi.loadSensors(stationId, stationName)
                        tabBar.currentIndex = 1
                    }
                }
            }
        }
    }

    Connections {
        target: stationsApi

        function onStationAdded(id, name) {
            allStations.push({ id: id, name: name })
        }

        function onStationsLoaded() {
            errorLabel.text = ""
            filterStations()
        }

        function onErrorOccurred(message) {
            errorLabel.text = message
        }
    }

    Component.onCompleted: {
        stationsApi.loadStations()
    }
}