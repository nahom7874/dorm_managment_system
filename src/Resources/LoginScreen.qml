import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Item {
    id: root

    // Access to the C++ ViewModel
    property var viewModel

    Rectangle {
        anchors.fill: parent
        color: "#f0f0f0"

        ColumnLayout {
            anchors.centerIn: parent
            width: 300
            spacing: 20

            Text {
                text: viewModel.isFirstRun ? "Create Superadmin" : "Login"
                font.pixelSize: 24
                font.bold: true
                Layout.alignment: Qt.AlignHCenter
            }

            TextField {
                id: usernameField
                placeholderText: "Username"
                Layout.fillWidth: true
                onTextChanged: viewModel.username = text
            }

            TextField {
                id: passwordField
                placeholderText: "Password"
                echoMode: TextInput.Password
                Layout.fillWidth: true
                onTextChanged: viewModel.password = text
                onAccepted: submitBtn.clicked()
            }
            
            Label {
                text: viewModel.errorMessage
                color: "red"
                wrapMode: Text.WordWrap
                Layout.fillWidth: true
                visible: text.length > 0
            }

            Button {
                id: submitBtn
                text: viewModel.isFirstRun ? "Create Account" : "Login"
                Layout.fillWidth: true
                onClicked: {
                    if (viewModel.isFirstRun) {
                        viewModel.createSuperAdmin()
                    } else {
                        viewModel.login()
                    }
                }
            }
        }
    }
}
