import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Rectangle {
    id: root
    width: 250
    color: "#2c3e50"
    
    property string userRole: "" 
    
    signal navigate(string screen)
    signal logout()

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 20
        spacing: 10

        Text {
            text: "DMS Admin"
            font.pixelSize: 24
            font.bold: true
            color: "white"
            Layout.alignment: Qt.AlignHCenter
            Layout.bottomMargin: 30
        }
        
        Button {
            text: "Admins"
            Layout.fillWidth: true
            visible: userRole === "superadmin"
            onClicked: root.navigate("admins")
        }

        Button {
            text: "Dashboard"
            Layout.fillWidth: true
            onClicked: root.navigate("dashboard")
        }

        Button {
            text: "Students"
            Layout.fillWidth: true
            onClicked: root.navigate("students")
        }

        Button {
            text: "Dorms"
            Layout.fillWidth: true
            onClicked: root.navigate("dorms")
        }

        Button {
            text: "Rooms"
            Layout.fillWidth: true
            onClicked: root.navigate("rooms")
        }

        Item { Layout.fillHeight: true } // Spacer

        Button {
            text: "Logout"
            Layout.fillWidth: true
            onClicked: root.logout()
        }
    }
}
