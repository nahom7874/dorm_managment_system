import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Item {
    id: root

    property var viewModel

    Component.onCompleted: {
        // Refresh list
    }

    Rectangle {
        anchors.fill: parent
        color: "#f9f9f9"

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 20
            spacing: 20

            RowLayout {
                Layout.fillWidth: true
                spacing: 15
                Text {
                    text: "Admins"
                    font.pixelSize: 28
                    font.bold: true
                }

                TextField {
                    id: adminSearch
                    placeholderText: "Search username..."
                    Layout.fillWidth: true
                    onTextChanged: if (viewModel) viewModel.searchQuery = text
                }

                Button {
                    text: "+ Add Admin"
                    onClicked: {
                        addAdminDialog.isEditing = false
                        addAdminDialog.open()
                    }
                }
            }

            ListView {
                id: adminsList
                Layout.fillWidth: true
                Layout.fillHeight: true
                clip: true
                model: viewModel ? viewModel.admins : []
                delegate: Rectangle {
                    width: adminsList.width
                    height: 60
                    color: "white"
                    border.color: "#ddd"
                    radius: 5

                    RowLayout {
                        anchors.fill: parent
                        anchors.margins: 10
                        
                        ColumnLayout {
                            Layout.preferredWidth: 200
                            Text { 
                                text: modelData.username 
                                font.bold: true 
                            }
                            Text { 
                                text: modelData.role 
                                color: "gray"
                                font.pixelSize: 12
                            }
                        }

                        Text { 
                            text: modelData.disabled ? "DISABLED" : "ACTIVE"
                            color: modelData.disabled ? "red" : "green"
                            font.bold: true
                            Layout.preferredWidth: 100
                        }

                        Item { Layout.fillWidth: true }

                        Button {
                            text: modelData.disabled ? "Enable" : "Disable"
                            // Can't disable superadmins or self (handled in backend but good to hide in UI)
                            // For now, let backend handle permission checks, but visual feedback is good.
                            visible: modelData.role !== "superadmin" 
                            onClicked: viewModel.toggleStatus(modelData.uuid)
                        }

                        Button {
                            text: "Edit"
                            onClicked: {
                                addAdminDialog.isEditing = true
                                addAdminDialog.editingUuid = modelData.uuid
                                addAdminDialog.usernameText = modelData.username
                                addAdminDialog.passwordText = "" // Don't show hashed password
                                addAdminDialog.isSuper = (modelData.role === "superadmin")
                                addAdminDialog.open()
                            }
                        }

                        Button {
                            text: "Delete"
                            visible: modelData.role !== "superadmin"
                            onClicked: viewModel.deleteAdmin(modelData.uuid)
                        }
                    }
                }
            }
        }
    }

    Dialog {
        id: addAdminDialog
        title: addAdminDialog.isEditing ? "Edit Admin" : "Add New Admin"
        width: 300
        modal: true

        property bool isEditing: false
        property string editingUuid: ""
        
        property alias usernameText: usernameInput.text
        property alias passwordText: passwordInput.text
        property alias isSuper: superCheck.checked

        ColumnLayout {
            anchors.fill: parent
            spacing: 10
            
            TextField { id: usernameInput; placeholderText: "Username"; Layout.fillWidth: true }
            TextField { id: passwordInput; placeholderText: addAdminDialog.isEditing ? "New Password (optional)" : "Password"; echoMode: TextInput.Password; Layout.fillWidth: true }
            CheckBox { 
                id: superCheck
                text: "Superadmin"
                checked: false
            }

            Text {
                text: viewModel ? viewModel.errorMessage : ""
                color: "red"
                wrapMode: Text.WordWrap
                Layout.fillWidth: true
                visible: text !== ""
            }
        }

        footer: DialogButtonBox {
            // Note: We use custom buttons and DON'T set roles that cause auto-close 
            // OR we handle the close explicitly.
            Button {
                text: addAdminDialog.isEditing ? "Update" : "Add"
                onClicked: {
                    if (addAdminDialog.isEditing) {
                        viewModel.updateAdmin(addAdminDialog.editingUuid, usernameInput.text, passwordInput.text, superCheck.checked)
                    } else {
                        viewModel.addAdmin(usernameInput.text, passwordInput.text, superCheck.checked)
                    }
                    // We DO NOT close here. User asked for explicit closure.
                    // If successful, inputs remain or are cleared as per logic.
                }
            }
            Button {
                text: "Close"
                onClicked: addAdminDialog.close()
            }
        }

        onClosed: {
            addAdminDialog.isEditing = false
            editingUuid = ""
            usernameInput.text = ""
            passwordInput.text = ""
            superCheck.checked = false
            if (viewModel) viewModel.clearError()
        }
    }
    
    Connections {
        target: viewModel
        function onAdminOperationError(message) {
            console.error(message)
            // Could add a global toast/message dialog here
        }
    }
}
