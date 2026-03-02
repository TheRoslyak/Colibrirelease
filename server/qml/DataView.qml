import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import ColibriSocket

Item {
    ColumnLayout {
        anchors.fill: parent
        spacing: 4

        Label {
            text: "Device State"
            font.bold: true
            font.pointSize: 11
        }

        HorizontalHeaderView {
            id: stateHeader
            syncView: stateTable
            Layout.fillWidth: true
            clip: true

            model: ["ID", "Bandwidth", "Latency", "Pkt Loss",
                    "Uptime", "CPU %", "Mem %", "Updated"]
        }

        TableView {
            id: stateTable
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            model: ServerController.dataModel
            columnWidthProvider: function(col) {
                var widths = [50, 110, 90, 90, 90, 70, 70, 90];
                return widths[col] || 80;
            }

            delegate: Rectangle {
                implicitHeight: 32
                border.width: 1
                border.color: "#ddd"
                color: {
                    if (column === 2 && model.latency !== undefined) {
                        var lat = parseFloat(model.latency);
                        if (lat > ServerController.latencyCrit) return "#ffcccc";
                        if (lat > ServerController.latencyWarn) return "#fff3cc";
                    }
                    if (column === 3 && model.packetLoss !== undefined) {
                        var pkt = parseFloat(model.packetLoss);
                        if (pkt > ServerController.pktLossCrit) return "#ffcccc";
                        if (pkt > ServerController.pktLossWarn) return "#fff3cc";
                    }
                    if (column === 5 && model.cpuUsage !== undefined) {
                        var cpu = parseInt(model.cpuUsage);
                        if (cpu > ServerController.cpuCrit) return "#ffcccc";
                        if (cpu > ServerController.cpuWarn) return "#fff3cc";
                    }
                    if (column === 6 && model.memoryUsage !== undefined) {
                        var mem = parseInt(model.memoryUsage);
                        if (mem > ServerController.memCrit) return "#ffcccc";
                        if (mem > ServerController.memWarn) return "#fff3cc";
                    }
                    return "white";
                }

                Text {
                    anchors.centerIn: parent
                    font.pointSize: 9
                    text: {
                        switch (column) {
                        case 0: return model.clientId ?? ""
                        case 1: return model.bandwidth ?? ""
                        case 2: return model.latency ?? ""
                        case 3: return model.packetLoss ?? ""
                        case 4: return model.uptime ?? ""
                        case 5: return model.cpuUsage ?? ""
                        case 6: return model.memoryUsage ?? ""
                        case 7: return model.lastUpdate ?? ""
                        }
                        return ""
                    }
                }
            }
        }
    }
}
