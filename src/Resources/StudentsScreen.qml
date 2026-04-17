import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Item {
    id: root

    property var viewModel

    Component.onCompleted: {
        if (viewModel) viewModel.loadStudents()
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
                    text: "Students"
                    font.pixelSize: 28
                    font.bold: true
                }

                TextField {
                    id: searchField
                    placeholderText: "Search name, dept, phone..."
                    Layout.fillWidth: true
                    onTextChanged: if (studentsViewModel) studentsViewModel.searchQuery = text
                }

                ComboBox {
                    id: listDormFilter
                    textRole: "name"
                    valueRole: "uuid"
                    model: {
                        let m = [{name: "All Dorms", uuid: ""}]
                        if (dormsViewModel) {
                            for (let d of dormsViewModel.dorms) m.push(d)
                        }
                        return m
                    }
                    onCurrentValueChanged: if (studentsViewModel) studentsViewModel.filterDormUuid = currentValue
                    Layout.preferredWidth: 200
                }

                Button {
                    text: "+ Add Student"
                    onClicked: {
                        addStudentDialog.isEditing = false
                        addStudentDialog.open()
                    }
                }
            }

            ListView {
                id: studentsList
                Layout.fillWidth: true
                Layout.fillHeight: true
                clip: true
                model: studentsViewModel ? studentsViewModel.students : []
                delegate: Rectangle {
                    width: studentsList.width
                    height: 70
                    color: "white"
                    border.color: "#ddd"
                    radius: 8

                    RowLayout {
                        anchors.fill: parent
                        anchors.margins: 12
                        spacing: 15

                        ColumnLayout {
                            Layout.preferredWidth: 200
                            Text { text: modelData.fullName; font.bold: true; font.pixelSize: 16 }
                            Text { text: modelData.department; color: "#666"; font.pixelSize: 12 }
                        }

                        Text { text: "Year: " + modelData.year; Layout.preferredWidth: 60 }
                        Text { text: modelData.phone; Layout.preferredWidth: 120; color: "#444" }

                        ColumnLayout {
                            Layout.fillWidth: true
                            Text {
                                text: modelData.assignedRoomUuid ? "Assigned" : "Unassigned"
                                color: modelData.assignedRoomUuid ? "green" : "orange"
                                font.bold: true
                            }
                        }

                        RowLayout {
                            spacing: 5
                            Button {
                                text: modelData.assignedRoomUuid ? "Change" : "Assign"
                                onClicked: {
                                    assignDialog.studentUuid = modelData.uuid
                                    assignDialog.open()
                                }
                            }

                            Button {
                                text: "Unassign"
                                visible: modelData.assignedRoomUuid
                                onClicked: studentsViewModel.deallocateStudent(modelData.uuid)
                            }

                            Button {
                                text: "Alert"
                                visible: dashboardViewModel.enableViolations
                                onClicked: {
                                    violationDialog.studentUuid = modelData.uuid
                                    violationDialog.open()
                                }
                            }

                            Button {
                                text: "Edit"
                                onClicked: {
                                    addStudentDialog.isEditing = true
                                    addStudentDialog.editingUuid = modelData.uuid
                                    addStudentDialog.nameText = modelData.fullName
                                    addStudentDialog.genderIndex = addStudentDialog.genderModel.indexOf(modelData.gender)
                                    addStudentDialog.deptIndex = addStudentDialog.deptModel.indexOf(modelData.department)
                                    addStudentDialog.yearValue = modelData.year
                                    addStudentDialog.phoneText = modelData.phone
                                    addStudentDialog.originText = modelData.originLocation
                                    addStudentDialog.typeIndex = addStudentDialog.typeModel.indexOf(modelData.admissionType)
                                    addStudentDialog.open()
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
                                onClicked: studentsViewModel.deleteStudent(modelData.uuid)
                            }
                        }
                    }
                }
            }
        }
    }

    Component {
        id: studentDelegate
        Rectangle {
            width: studentsList.width
            height: 70
            color: "#f8f9fa"
            radius: 8
            border.color: "#dee2e6"

            RowLayout {
                anchors.fill: parent
                anchors.margins: 15
                spacing: 15

                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 2
                    Text { text: modelData.fullName; font.bold: true; font.pixelSize: 16 }
                    Text {
                        text: modelData.department + " | Year " + modelData.year + " | " + modelData.phone
                        color: "#6c757d"
                        font.pixelSize: 12
                    }
                }

                RowLayout {
                    spacing: 8

                    Button {
                        text: modelData.assignedRoomUuid ? "Change Room" : "Assign Room"
                        onClicked: {
                            assignDialog.studentUuid = modelData.uuid
                            // Reset filter to student's current dorm context or all
                            assignDialog.open()
                        }
                    }

                    Button {
                        text: "Violations"
                        visible: dashboardViewModel.enableViolations
                        onClicked: {
                            violationDialog.studentUuid = modelData.uuid
                            violationDialog.open()
                        }
                    }

                    Button {
                        // icon.name: "edit" // Assuming this is a custom icon, removed for standard QML
                        text: "Edit"
                        onClicked: {
                            addStudentDialog.isEditing = true
                            addStudentDialog.editingUuid = modelData.uuid
                            addStudentDialog.nameText = modelData.fullName
                            addStudentDialog.genderIndex = addStudentDialog.genderModel.indexOf(modelData.gender)
                            addStudentDialog.deptIndex = addStudentDialog.deptModel.indexOf(modelData.department)
                            addStudentDialog.yearValue = modelData.year
                            addStudentDialog.phoneText = modelData.phone
                            addStudentDialog.originText = modelData.originLocation
                            addStudentDialog.typeIndex = addStudentDialog.typeModel.indexOf(modelData.admissionType)
                            addStudentDialog.open()
                        }
                    }

                    Button {
                        text: "Delete"
                        // palette.button: "red" // Removed for standard QML, use background/color
                        background: Rectangle { color: "red"; radius: 4 }
                        contentItem: Text {
                            text: parent.text
                            font: parent.font
                            color: "white"
                            horizontalAlignment: Text.AlignHCenter
                            verticalAlignment: Text.AlignVCenter
                        }
                        onClicked: studentsViewModel.deleteStudent(modelData.uuid)
                    }
                }
            }
        }
    }

    Dialog {
        id: violationDialog
        title: "Add Violation"
        width: 400
        modal: true

        property string studentUuid: ""

        ColumnLayout {
            anchors.fill: parent
            spacing: 10

            TextField { id: vTypeInput; placeholderText: "Violation Type (e.g., Noise, Damange)"; Layout.fillWidth: true }
            TextField { id: vDescInput; placeholderText: "Description"; Layout.fillWidth: true }
            TextField { id: vFineInput; placeholderText: "Fine Amount"; Layout.fillWidth: true; inputMethodHints: Qt.ImhFormattedNumbersOnly }

            Text {
                text: studentsViewModel ? studentsViewModel.errorMessage : ""
                color: "red"
                wrapMode: Text.WordWrap
                Layout.fillWidth: true
                visible: text !== ""
            }
        }

        footer: DialogButtonBox {
            Button {
                text: "Add"
                onClicked: {
                    studentsViewModel.addViolation(violationDialog.studentUuid, vTypeInput.text, vDescInput.text, parseFloat(vFineInput.text))
                }
            }
            Button {
                text: "Close"
                onClicked: violationDialog.close()
            }
        }

        onClosed: {
            if (studentsViewModel) studentsViewModel.clearError()
        }
    }

    Dialog {
        id: assignDialog
        title: "Assign Room"
        width: 400
        modal: true

        property string studentUuid: ""

        ColumnLayout {
            anchors.fill: parent
            spacing: 12

            Text { text: "Filter by Dorm:"; font.pixelSize: 12 }
            ComboBox {
                id: assignDormFilter
                Layout.fillWidth: true
                textRole: "name"
                valueRole: "uuid"
                model: {
                    let m = [{name: "All Dorms", uuid: ""}]
                    if (dormsViewModel) {
                        for (let d of dormsViewModel.dorms) m.push(d)
                    }
                    return m
                }
                onCurrentValueChanged: if (studentsViewModel) studentsViewModel.filterDormUuid = currentValue
            }

            Text { text: "Select Room:"; font.pixelSize: 12 }
            ComboBox {
                id: roomCombo
                Layout.fillWidth: true
                textRole: "roomNumber"
                valueRole: "uuid"
                model: studentsViewModel ? studentsViewModel.availableRooms : []
                displayText: currentIndex === -1 ? "Select Room" : "Room " + currentText + " (" + (model[currentIndex].occupiedCount) + "/" + (model[currentIndex].numberOfBeds) + ")"
            }

            Text {
                text: studentsViewModel ? studentsViewModel.errorMessage : ""
                color: "red"
                wrapMode: Text.WordWrap
                Layout.fillWidth: true
                visible: text !== ""
            }
        }

        footer: DialogButtonBox {
            Button {
                text: "Assign"
                onClicked: {
                    if (roomCombo.currentIndex >= 0) {
                        studentsViewModel.assignRoom(assignDialog.studentUuid, roomCombo.currentValue)
                    }
                }
            }
            Button {
                text: "Close"
                onClicked: assignDialog.close()
            }
        }

        onClosed: {
            if (studentsViewModel) {
                studentsViewModel.clearError()
                // Synchronize main list filter back
                studentsViewModel.filterDormUuid = listDormFilter.currentValue
            }
        }
    }

    Dialog {
        id: addStudentDialog
        title: addStudentDialog.isEditing ? "Edit Student" : "Add New Student"
        width: 400
        modal: true

        property bool isEditing: false
        property string editingUuid: ""

        // Form properties for easy setting/getting
        property alias nameText: nameInput.text
        property alias genderIndex: genderCombo.currentIndex
        property alias deptIndex: deptCombo.currentIndex
        property alias yearValue: yearInput.value
        property alias phoneText: phoneInput.text
        property alias originText: originInput.text
        property alias typeIndex: typeCombo.currentIndex

        property var genderModel: ["Male", "Female"]
        property var deptModel: ["Computer Science", "Electrical Engineering", "Business", "Architecture", "Medicine", "Civil Engineering"]
        property var typeModel: ["Regular", "Self-Sponsored"]

        ColumnLayout {
            anchors.fill: parent
            spacing: 10

            TextField { id: nameInput; placeholderText: "Full Name"; Layout.fillWidth: true }

            ComboBox {
                id: genderCombo
                model: addStudentDialog.genderModel
                Layout.fillWidth: true
            }

            ComboBox {
                id: deptCombo
                model: addStudentDialog.deptModel
                Layout.fillWidth: true
            }

            RowLayout {
                Text { text: "Year:" }
                SpinBox {
                    id: yearInput
                    from: 1
                    to: 7
                    value: 1
                    Layout.fillWidth: true
                }
            }

            TextField { id: phoneInput; placeholderText: "Phone"; Layout.fillWidth: true }
            TextField { id: originInput; placeholderText: "Origin Location"; Layout.fillWidth: true }

            ComboBox {
                id: typeCombo
                model: addStudentDialog.typeModel
                Layout.fillWidth: true
            }

            Text {
                text: studentsViewModel ? studentsViewModel.errorMessage : ""
                color: "red"
                wrapMode: Text.WordWrap
                Layout.fillWidth: true
                visible: text !== ""
            }
        }

        footer: DialogButtonBox {
            Button {
                text: addStudentDialog.isEditing ? "Update" : "Add"
                onClicked: {
                    if (addStudentDialog.isEditing) {
                        studentsViewModel.updateStudent(addStudentDialog.editingUuid, nameInput.text, genderCombo.currentText, deptCombo.currentText, yearInput.value, phoneInput.text, originInput.text, typeCombo.currentText)
                    } else {
                        studentsViewModel.addStudent(nameInput.text, genderCombo.currentText, deptCombo.currentText, yearInput.value, phoneInput.text, originInput.text, typeCombo.currentText)
                    }
                }
            }
            Button {
                text: "Close"
                onClicked: addStudentDialog.close()
            }
        }

        onClosed: {
            addStudentDialog.isEditing = false
            addStudentDialog.editingUuid = ""
            nameInput.text = ""
            genderCombo.currentIndex = 0
            deptCombo.currentIndex = 0
            yearInput.value = 1
            phoneInput.text = ""
            originInput.text = ""
            typeCombo.currentIndex = 0
            if (studentsViewModel) studentsViewModel.clearError()
        }
    }
}
