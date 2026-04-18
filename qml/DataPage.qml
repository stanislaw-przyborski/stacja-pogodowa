import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtCharts

Item {
    property var currentMeasurements: []
    property var chartPoints: []
    property var allPoints: []
    property string currentStation: ""
    property string currentSensor: ""
    property bool isHistory: false

    function drawChart(measurements) {
        lineSeries.clear()

        if (measurements.length === 0) return

        measurements.sort(function(a, b) {
            return a.date < b.date ? -1 : a.date > b.date ? 1 : 0
        })

        var dates = []
        var dateSet = {}
        var minVal = 1e9, maxVal = -1e9
        var minTime = null, maxTime = null

        for (var i = 0; i < measurements.length; i++) {
            var dt = new Date(measurements[i].date.replace(" ", "T"))
            var val = measurements[i].value

            lineSeries.append(dt.getTime(), val)

            if (val < minVal) minVal = val
            if (val > maxVal) maxVal = val
            if (minTime === null || dt < minTime) minTime = dt
            if (maxTime === null || dt > maxTime) maxTime = dt

            var day = measurements[i].date.substring(0, 10)
            if (!dateSet[day]) {
                dateSet[day] = true
                dates.push(day)
            }

            allPoints.push({
                date: measurements[i].date,
                value: val
            })
        }

        dates.sort()
        fromDate.model = dates
        toDate.model = dates
        fromDate.currentIndex = 0
        toDate.currentIndex = dates.length - 1

        axisX.min = minTime
        axisX.max = maxTime
        var range = maxVal - minVal
        if (range === 0) range = 1
        axisY.min = minVal - range * 0.05
        axisY.max = maxVal + range * 0.05
    }

    function filterChart() {
        lineSeries.clear()
        var from = fromDate.currentText
        var to = toDate.currentText

        var minVal = 1e9, maxVal = -1e9
        var minTime = null, maxTime = null

        for (var i = 0; i < allPoints.length; i++) {
            var day = allPoints[i].date.substring(0, 10)
            if (day >= from && day <= to) {
                var dt = new Date(allPoints[i].date.replace(" ", "T"))
                var val = allPoints[i].value
                lineSeries.append(dt.getTime(), val)

                if (val < minVal) minVal = val
                if (val > maxVal) maxVal = val
                if (minTime === null || dt < minTime) minTime = dt
                if (maxTime === null || dt > maxTime) maxTime = dt
            }
        }

        if (minTime !== null) {
            axisX.min = minTime
            axisX.max = maxTime
            var range = maxVal - minVal
            if (range === 0) range = 1
            axisY.min = minVal - range * 0.05
            axisY.max = maxVal + range * 0.05
        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 10

        Label {
            id: headerLabel
            text: "Wybierz czujnik w zakładce Czujniki"
            font.pixelSize: 18
            font.bold: true
        }

        Label {
            id: valueLabel
            text: ""
            font.pixelSize: 28
            color: "#4CAF50"
        }

        Label {
            id: dateLabel
            text: ""
            font.pixelSize: 14
            opacity: 0.7
        }

        Rectangle {
            Layout.fillWidth: true
            height: 1
            color: "#333333"
        }

        Label {
            id: statsLabel
            text: ""
            font.pixelSize: 20
            lineHeight: 1.2
            wrapMode: Text.Wrap
            Layout.fillWidth: true
        }

        RowLayout {
            Layout.fillWidth: true
            visible: !isHistory && lineSeries.count > 0

            Label { text: "Pokaż:"; font.pixelSize: 14 }
            ComboBox {
                id: timeRange
                model: ["Wszystko", "Ostatnie 6h", "Ostatnie 12h"]
                onCurrentTextChanged: {
                    lineSeries.clear()
                    var pts = []
                    var minVal = 1e9, maxVal = -1e9
                    var minTime = null, maxTime = null

                    if (currentText === "Wszystko") {
                        pts = allPoints
                    } else {
                        var hours = 6
                        if (currentText === "Ostatnie 12h") hours = 12
                        var now = new Date()
                        var cutoff = new Date(now.getTime() - hours * 3600000)

                        for (var i = 0; i < allPoints.length; i++) {
                            var dt = new Date(allPoints[i].date.replace(" ", "T"))
                            if (dt >= cutoff) {
                                pts.push(allPoints[i])
                            }
                        }
                    }

                    for (var j = 0; j < pts.length; j++) {
                        var dt2 = new Date(pts[j].date.replace(" ", "T"))
                        var val = pts[j].value
                        lineSeries.append(dt2.getTime(), val)
                        if (val < minVal) minVal = val
                        if (val > maxVal) maxVal = val
                        if (minTime === null || dt2 < minTime) minTime = dt2
                        if (maxTime === null || dt2 > maxTime) maxTime = dt2
                    }

                    if (minTime !== null) {
                        axisX.min = minTime
                        axisX.max = maxTime
                        var range = maxVal - minVal
                        if (range === 0) range = 1
                        axisY.min = minVal - range * 0.05
                        axisY.max = maxVal + range * 0.05
                    }
                }
            }
        }

        RowLayout {
            Layout.fillWidth: true
            visible: isHistory

            Label { text: "Od:"; font.pixelSize: 14 }
            ComboBox {
                id: fromDate
                Layout.preferredWidth: 160
                model: []
            }

            Label { text: "Do:"; font.pixelSize: 14 }
            ComboBox {
                id: toDate
                Layout.preferredWidth: 160
                model: []
            }

            Button {
                text: "Filtruj"
                onClicked: {
                    filterError.text = ""
                    if (fromDate.currentText > toDate.currentText) {
                        filterError.text = "Błąd: data 'Od' jest późniejsza niż 'Do'"
                        return
                    }
                    filterChart()
                    valueLabel.text = lineSeries.count + " pomiarów"
                }
            }

            Button {
                text: "Resetuj"
                onClicked: {
                    filterError.text = ""
                    fromDate.currentIndex = 0
                    toDate.currentIndex = toDate.count - 1
                    filterChart()
                    valueLabel.text = allPoints.length + " pomiarów"
                }
            }

            Label {
                id: filterError
                text: ""
                color: "red"
                font.pixelSize: 14
                visible: isHistory
            }
        }

        ChartView {
            id: chartView
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.minimumHeight: 250
            antialiasing: true
            backgroundColor: "#1e1e1e"
            legend.visible: false
            margins.bottom: 20
            margins.left: 20

            DateTimeAxis {
                id: axisX
                format: "MM-dd HH:mm"
                labelsColor: "#999999"
                gridLineColor: "#333333"
                tickCount: 5
                titleText: "Data i godzina"
            }

            ValueAxis {
                id: axisY
                labelsColor: "#999999"
                gridLineColor: "#333333"
                tickCount: 5
                titleText: "µg/m³"
                min: 0
                max: 100
            }

            LineSeries {
                id: lineSeries
                axisX: axisX
                axisY: axisY
                color: "#4CAF50"
                width: 2
            }
        }

        RowLayout {
            Layout.fillWidth: true

            Button {
                text: "Zapisz do historii"
                visible: currentMeasurements.length > 0
                onClicked: {
                    history.saveData(currentStation, currentSensor, currentMeasurements)
                }
            }

            Label {
                id: saveStatus
                text: ""
                font.pixelSize: 14
                color: "#4CAF50"
            }
        }
    }

    Connections {
        target: dataApi

        function onDataLoaded(sensorName, stationName, lastValue, lastDate, stats, measurements) {
            isHistory = false
            headerLabel.text = sensorName + " — " + stationName
            valueLabel.text = lastValue
            dateLabel.text = lastDate ? "Ostatni pomiar: " + lastDate : ""
            statsLabel.text = stats
            currentMeasurements = measurements
            currentStation = stationName
            currentSensor = sensorName
            saveStatus.text = ""
            allPoints = []
            timeRange.currentIndex = 0
            drawChart(measurements)
        }
    }

    Connections {
        target: history

        function onHistoryLoaded(sensorName, stationName, measurements) {
            isHistory = true
            headerLabel.text = sensorName + " — " + stationName + " (historia)"
            valueLabel.text = measurements.length + " pomiarów"
            dateLabel.text = "Dane z lokalnej bazy"
            currentMeasurements = []
            saveStatus.text = ""

            if (measurements.length === 0) {
                statsLabel.text = "Brak danych"
                lineSeries.clear()
                return
            }

            var minVal = 1e9, maxVal = -1e9, sum = 0
            var minDate = "", maxDate = ""

            for (var i = 0; i < measurements.length; i++) {
                var val = measurements[i].value
                if (val < minVal) { minVal = val; minDate = measurements[i].date }
                if (val > maxVal) { maxVal = val; maxDate = measurements[i].date }
                sum += val
            }

            var n = measurements.length
            statsLabel.text = "Min: " + minVal.toFixed(1) + " (" + minDate + ")" +
                "\nMax: " + maxVal.toFixed(1) + " (" + maxDate + ")" +
                "\nŚrednia: " + (sum / n).toFixed(2) + " µg/m³"

            allPoints = []
            drawChart(measurements)
        }

        function onDataSaved(message) {
            saveStatus.text = message
        }
    }
}