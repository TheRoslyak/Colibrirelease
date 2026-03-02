import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import ColibriSocket

ApplicationWindow {
    visible: true
    width: 1200
    height: 800
    title: "ColibriSocket Server"

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 10

        RowLayout {
            Layout.fillWidth: true
            spacing: 10

            Button {
                text: ServerController.serverRunning
                      ? "Stop Server" : "Start Server"
                onClicked: {
                    if (ServerController.serverRunning)
                        ServerController.stopServer()
                    else
                        ServerController.startServer()
                }
            }

            Button {
                text: "Settings"
                onClicked: settingsDialog.open()
            }

            Item { Layout.fillWidth: true }
        }

        SplitView {
            Layout.fillWidth: true
            Layout.fillHeight: true
            orientation: Qt.Vertical

            SplitView {
                orientation: Qt.Horizontal
                SplitView.preferredHeight: 300
                SplitView.minimumHeight: 150

                ClientsView {
                    SplitView.preferredWidth: 500
                    SplitView.minimumWidth: 300
                }

                DataView {
                    SplitView.fillWidth: true
                    SplitView.minimumWidth: 300
                }
            }

            ScrollView {
                SplitView.preferredHeight: 200
                SplitView.minimumHeight: 80

                TextArea {
                    readOnly: true
                    text: ServerController.logText
                    font.family: "Consolas"
                    font.pointSize: 9
                    wrapMode: TextArea.Wrap
                    background: Rectangle {
                        color: "#1e1e1e"
                        border.color: "#3c3c3c"
                    }
                    color: "#d4d4d4"
                }
            }
        }
    }

    Dialog {
        id: settingsDialog
        title: "Threshold Settings"
        anchors.centerIn: parent
        width: 420
        modal: true
        standardButtons: Dialog.Ok | Dialog.Cancel

        onOpened: {
            cpuWarnField.value = ServerController.cpuWarn
            cpuCritField.value = ServerController.cpuCrit
            memWarnField.value = ServerController.memWarn
            memCritField.value = ServerController.memCrit
            latWarnField.value = ServerController.latencyWarn
            latCritField.value = ServerController.latencyCrit
            pktWarnField.value = ServerController.pktLossWarn
            pktCritField.value = ServerController.pktLossCrit
        }

        onAccepted: {
            ServerController.cpuWarn = cpuWarnField.value
            ServerController.cpuCrit = cpuCritField.value
            ServerController.memWarn = memWarnField.value
            ServerController.memCrit = memCritField.value
            ServerController.latencyWarn = latWarnField.value
            ServerController.latencyCrit = latCritField.value
            ServerController.pktLossWarn = pktWarnField.value
            ServerController.pktLossCrit = pktCritField.value
        }

        GridLayout {
            columns: 3
            columnSpacing: 12
            rowSpacing: 8
            anchors.fill: parent

            Label { text: "Metric"; font.bold: true }
            Label { text: "Warning"; font.bold: true }
            Label { text: "Critical"; font.bold: true }

            Label { text: "CPU (%)" }
            SpinBox { id: cpuWarnField; from: 0; to: 100; editable: true }
            SpinBox { id: cpuCritField; from: 0; to: 100; editable: true }

            Label { text: "Memory (%)" }
            SpinBox { id: memWarnField; from: 0; to: 100; editable: true }
            SpinBox { id: memCritField; from: 0; to: 100; editable: true }

            Label { text: "Latency (ms)" }
            SpinBox { id: latWarnField; from: 0; to: 10000; editable: true }
            SpinBox { id: latCritField; from: 0; to: 10000; editable: true }

            Label { text: "Packet Loss (%)" }
            SpinBox { id: pktWarnField; from: 0; to: 100; editable: true }
            SpinBox { id: pktCritField; from: 0; to: 100; editable: true }
        }
    }
}
