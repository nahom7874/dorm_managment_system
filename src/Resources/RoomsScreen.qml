import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Item {
    id: root
    property var viewModel: roomsViewModel

    Component.onCompleted: {
        if (viewModel) viewModel.loadData()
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
                    text: "Rooms"
                    font.pixelSize: 28
                    font.bold: true
                }

                TextField {
                    id: searchField
                    placeholderText: "Search room #, dorm..."
                    Layout.fillWidth: true
                    onTextChanged: if (viewModel) viewModel.searchQuery = text
                }

                ComboBox {
                    id: dormFilter
                    textRole: "name"
                    valueRole: "uuid"
                    model: {
                        let m = [{name: "All Dorms", uuid: ""}]
                        if (viewModel) {
                            for (let d of viewModel.dorms) m.push(d)
                        }
                        return m
                    }
                    onCurrentValueChanged: if (viewModel) viewModel.filterDormUuid = currentValue
                    Layout.preferredWidth: 150
                }

                ComboBox {
                    id: floorFilter
                    model: ["All Floors", "Floor 0", "Floor 1", "Floor 2", "Floor 3", "Floor 4"]
                    onCurrentIndexChanged: if (viewModel) viewModel.filterFloor = currentIndex - 1
                    Layout.preferredWidth: 120
                }

                ComboBox {
                    id: availabilityFilter
                    model: ["All Status", "Available", "Full"]
                    onCurrentIndexChanged: {
                        let val = "all"
                        if (currentIndex === 1) val = "available"
                        if (currentIndex === 2) val = "full"
                        if (viewModel) viewModel.filterAvailability = val
                    }
                    Layout.preferredWidth: 120
                }

                Button {
                    text: "+ Add Room"
                    onClicked: {
                        addRoomDialog.isEditing = false
                        addRoomDialog.open()
                    }
                }
            }

            ListView {
                id: roomsList
                Layout.fillWidth: true
                Layout.fillHeight: true
                clip: true
                spacing: 10
                model: viewModel ? viewModel.rooms : []
                delegate: Rectangle {
                    width: roomsList.width
                    height: 75
                    color: "white"
                    border.color: "#ddd"
                    radius: 8

                    RowLayout {
                        anchors.fill: parent
                        anchors.margins: 15
                        spacing: 20

                        ColumnLayout {
                            Layout.preferredWidth: 120
                            Text { text: "Room " + modelData.roomNumber; font.bold: true; font.pixelSize: 18 }
                            Text { text: modelData.dormName; color: "#666"; font.pixelSize: 12 }
                        }

                        Text { 
                            text: "Floor " + modelData.floor
                            Layout.preferredWidth: 80 
                            font.pixelSize: 14
                        }
                        
                        ColumnLayout {
                            Layout.fillWidth: true
                            ProgressBar {
                                value: modelData.occupiedCount
                                from: 0
                                to: modelData.numberOfBeds
                                Layout.preferredWidth: 150
                            }
                            Text { 
                                text: modelData.occupiedCount + " / " + modelData.numberOfBeds + " Beds"
                                font.pixelSize: 11
                                color: modelData.occupiedCount >= modelData.numberOfBeds ? "red" : "#888"
                            }
                        }

                        RowLayout {
                            spacing: 10
                            Button {
                                text: "Edit"
                                onClicked: {
                                    addRoomDialog.isEditing = true
                                    addRoomDialog.editingUuid = modelData.uuid
                                    addRoomDialog.roomNumber = modelData.roomNumber
                                    addRoomDialog.floorValue = modelData.floor
                                    addRoomDialog.bedsValue = modelData.numberOfBeds.toString()
                                    addRoomDialog.open()
                                }
                            }

                            Button {
                                text: "Delete"
                                background: Rectangle { color: "#e74c3c"; radius: 4 }
                                contentItem: Text {
                                    text: "Delete"
                                    color: "white"
                                    horizontalAlignment: Text.AlignHCenter
                                    verticalAlignment: Text.AlignVCenter
                                    font.bold: true
                                }
                                onClicked: viewModel.deleteRoom(modelData.uuid)
                            }
                        }
                    }
                }
            }
        }
    }

    Dialog {
        id: addRoomDialog
        title: addRoomDialog.isEditing ? "Edit Room" : (rangeCheck.checked ? "Add Room Range" : "Add New Room")
        width: 450
        modal: true

        property bool isEditing: false
        property string editingUuid: ""
        
        property alias roomNumber: numInput.text
        property alias floorValue: floorInput.value
        property alias bedsValue: bedsInput.text

        ColumnLayout {
            anchors.fill: parent
            spacing: 15

            ComboBox {
                id: dormCombo
                Layout.fillWidth: true
                textRole: "name"
                valueRole: "uuid"
                model: viewModel ? viewModel.dorms : []
                visible: !addRoomDialog.isEditing
            }

            CheckBox {
                id: rangeCheck
                text: "Add Multiple Rooms (Range)"
                visible: !addRoomDialog.isEditing
            }

            RowLayout {
                visible: !rangeCheck.checked
                TextField { id: numInput; placeholderText: "Room Number"; Layout.fillWidth: true }
            }

            RowLayout {
                visible: rangeCheck.checked
                TextField { id: startInput; placeholderText: "Start Num"; Layout.fillWidth: true }
                TextField { id: endInput; placeholderText: "End Num"; Layout.fillWidth: true }
            }

            RowLayout {
                Text { text: "Floor:" }
                SpinBox { id: floorInput; from: 0; to: 10; Layout.fillWidth: true }
            }

            TextField { id: bedsInput; placeholderText: "Beds per Room"; text: "4"; Layout.fillWidth: true }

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
                text: addRoomDialog.isEditing ? "Update" : "Add"
                onClicked: {
                    if (addRoomDialog.isEditing) {
                        viewModel.updateRoom(addRoomDialog.editingUuid, numInput.text, floorInput.value, parseInt(bedsInput.text))
                    } else if (rangeCheck.checked) {
                        viewModel.addRoomRange(dormCombo.currentValue, startInput.text, endInput.text, floorInput.value, parseInt(bedsInput.text))
                    } else {
                        viewModel.addRoom(dormCombo.currentValue, numInput.text, floorInput.value, parseInt(bedsInput.text))
                    }
                }
            }
            Button {
                text: "Close"
                onClicked: addRoomDialog.close()
            }
        }

        onClosed: {
            addRoomDialog.isEditing = false
            addRoomDialog.editingUuid = ""
            numInput.text = ""
            startInput.text = ""
            endInput.text = ""
            floorInput.value = 0
            bedsInput.text = "4"
            rangeCheck.checked = false
            if (viewModel) viewModel.clearError()
        }
    }
}
