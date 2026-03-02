import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import ColibriSocket

Item {
    property int selectedRow: -1

    ColumnLayout {
        anchors.fill: parent
        spacing: 4

        Label {
            text: "Connected Clients"
            font.bold: true
            font.pointSize: 11
        }

        HorizontalHeaderView {
            id: clientHeader
            syncView: clientTable
            Layout.fillWidth: true
            clip: true

            model: ["ID", "IP Address", "Port", "Status", "Monitoring"]
        }

        TableView {
            id: clientTable
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            model: ServerController.clientModel
            selectionBehavior: TableView.SelectRows
            columnWidthProvider: function(col) {
                var widths = [50, 150, 80, 100, 100];
                return widths[col] || 80;
            }

            delegate: Rectangle {
                implicitHeight: 30
                border.width: 1
                border.color: "#ddd"
                color: row === selectedRow ? "#cce5ff" : "white"

                Text {
                    anchors.centerIn: parent
                    text: {
                        switch (column) {
                        case 0: return model.clientId ?? ""
                        case 1: return model.ipAddress ?? ""
                        case 2: return model.port ?? ""
                        case 3: return model.status ?? ""
                        case 4: return model.monitoring ? "ON" : "OFF"
                        }
                        return ""
                    }
                    color: {
                        if (column === 4) {
                            return model.monitoring ? "#28a745" : "#dc3545"
                        }
                        return "black"
                    }
                    font.bold: column === 4
                }

                MouseArea {
                    anchors.fill: parent
                    onClicked: {
                        selectedRow = row
                    }
                }
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 8

            Button {
                text: "Enable Monitoring"
                enabled: selectedRow >= 0
                onClicked: {
                    var cid = ServerController.clientModel.clientIdAtRow(selectedRow)
                    if (cid > 0) {
                        ServerController.enableMonitoring(cid)
                    }
                }
            }

            Button {
                text: "Disable Monitoring"
                enabled: selectedRow >= 0
                onClicked: {
                    var cid = ServerController.clientModel.clientIdAtRow(selectedRow)
                    if (cid > 0) {
                        ServerController.disableMonitoring(cid)
                    }
                }
            }

            Item { Layout.fillWidth: true }
        }
    }
}
