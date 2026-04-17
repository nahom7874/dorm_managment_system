import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Item {
    id: root
    property var viewModel

    Component.onCompleted: {
        if (viewModel) viewModel.loadDorms()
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
                    text: "Dorms"
                    font.pixelSize: 28
                    font.bold: true
                }

                TextField {
                    id: searchField
                    placeholderText: "Search name, location..."
                    Layout.fillWidth: true
                    onTextChanged: if (viewModel) viewModel.searchQuery = text
                }

                ComboBox {
                    id: genderFilter
                    model: ["All Genders", "Male Only", "Female Only", "Mixed Genders"]
                    onCurrentIndexChanged: {
                        let val = "all"
                        if (currentIndex === 1) val = "male"
                        if (currentIndex === 2) val = "female"
                        if (currentIndex === 3) val = "mixed"
                        if (viewModel) viewModel.filterGender = val
                    }
                    Layout.preferredWidth: 150
                }

                Button {
                    text: "+ Add Dorm"
                    onClicked: {
                        addDormDialog.isEditing = false
                        addDormDialog.open()
                    }
                }
            }

            ListView {
                id: dormsList
                Layout.fillWidth: true
                Layout.fillHeight: true
                clip: true
                model: viewModel ? viewModel.dorms : []
                delegate: Rectangle {
                    width: dormsList.width
                    height: 60
                    color: "white"
                    border.color: "#ddd"
                    radius: 5

                    RowLayout {
                        anchors.fill: parent
                        anchors.margins: 10
                        Text { 
                            text: modelData.name 
                            font.bold: true 
                            Layout.preferredWidth: 200
                        }
                        Text { text: modelData.location; Layout.preferredWidth: 150 }
                        Text { text: modelData.gender + " only"; Layout.preferredWidth: 100 }
                        Item { Layout.fillWidth: true }
                        Button {
                            text: "Edit"
                            onClicked: {
                                addDormDialog.isEditing = true
                                addDormDialog.editingUuid = modelData.uuid
                                addDormDialog.dormName = modelData.name
                                addDormDialog.locText = modelData.location
                                addDormDialog.genderIndex = addDormDialog.genderModel.indexOf(modelData.gender)
                                addDormDialog.open()
                            }
                        }

                        Item { Layout.fillWidth: true }
                        Button {
                            text: "Delete"
                            onClicked: viewModel.deleteDorm(modelData.uuid)
                        }
                    }
                }
            }
        }
    }

    Dialog {
        id: addDormDialog
        title: addDormDialog.isEditing ? "Edit Dorm" : "Add New Dorm"
        width: 400
        modal: true
        
        property bool isEditing: false
        property string editingUuid: ""
        
        property alias dormName: nameInput.text
        property alias locText: locInput.text
        property alias genderIndex: genderCombo.currentIndex
        
        property var genderModel: ["mixed", "male", "female"]

        ColumnLayout {
            anchors.fill: parent
            spacing: 10
            
            TextField { id: nameInput; placeholderText: "Dorm Name"; Layout.fillWidth: true }
            TextField { id: locInput; placeholderText: "Location"; Layout.fillWidth: true }
            ComboBox {
                id: genderCombo
                model: addDormDialog.genderModel
                Layout.fillWidth: true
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
            Button {
                text: addDormDialog.isEditing ? "Update" : "Add"
                onClicked: {
                    if (addDormDialog.isEditing) {
                        viewModel.updateDorm(addDormDialog.editingUuid, nameInput.text, genderCombo.currentText, locInput.text)
                    } else {
                        viewModel.addDorm(nameInput.text, genderCombo.currentText, locInput.text)
                    }
                }
            }
            Button {
                text: "Close"
                onClicked: addDormDialog.close()
            }
        }

        onClosed: {
            addDormDialog.isEditing = false
            addDormDialog.editingUuid = ""
            nameInput.text = ""
            locText = ""
            genderIndex = 0
            if (viewModel) viewModel.clearError()
        }
    }
}
