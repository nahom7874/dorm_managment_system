import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Item {
    id: root
    
    // Injected ViewModel
    property var viewModel

    Rectangle {
        anchors.fill: parent
        color: "#ffffff"

        ColumnLayout {
            anchors.centerIn: parent
            spacing: 30

            Text {
                text: "Dashboard"
                font.pixelSize: 32
                font.bold: true
                Layout.alignment: Qt.AlignHCenter
            }

            GridLayout {
                columns: 3
                columnSpacing: 20

                // Stat Card 1
                Rectangle {
                    width: 200
                    height: 120
                    color: "#f0f0f0"
                    radius: 8
                    
                    Column {
                        anchors.centerIn: parent
                        spacing: 10
                        Text { text: "Total Students"; font.pixelSize: 16; color: "#666" }
                        Text { text: viewModel ? viewModel.totalStudents : "0"; font.pixelSize: 36; font.bold: true; color: "#333" }
                    }
                }

                // Stat Card 2
                Rectangle {
                    width: 200
                    height: 120
                    color: "#f0f0f0"
                    radius: 8
                    
                    Column {
                        anchors.centerIn: parent
                        spacing: 10
                        Text { text: "Total Rooms"; font.pixelSize: 16; color: "#666" }
                        Text { text: viewModel ? viewModel.totalRooms : "0"; font.pixelSize: 36; font.bold: true; color: "#333" }
                    }
                }

                // Stat Card 3
                Rectangle {
                    width: 200
                    height: 120
                    color: "#f0f0f0"
                    radius: 8
                    
                    Column {
                        anchors.centerIn: parent
                        spacing: 10
                        Text { text: "Total Capacity"; font.pixelSize: 16; color: "#666" }
                        Text { text: viewModel ? viewModel.totalCapacity : "0"; font.pixelSize: 36; font.bold: true; color: "#333" }
                    }
                }
            }
            
            Button {
                text: "Refresh Stats"
                Layout.alignment: Qt.AlignHCenter
                onClicked: viewModel.refreshStats()
            }
        }
    }
}
