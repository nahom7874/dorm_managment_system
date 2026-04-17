import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Window {
    width: 1280
    height: 720
    visible: true
    title: qsTr("Dormitory Management System")
    
    // Global Access to ViewModels (injected from C++)
    property var loginVM: loginViewModel
    property var dashboardVM: dashboardViewModel
    property var studentsVM: studentsViewModel
    property var dormsVM: dormsViewModel // Added
    property var roomsVM: roomsViewModel // Added
    property var adminsVM: adminsViewModel // Added

    StackView {
        id: stackView
        anchors.fill: parent
        initialItem: loginScreen
    }

    Component {
        id: loginScreen
        LoginScreen {
            viewModel: loginVM
        }
    }

    Component {
        id: mainAppScreen
        RowLayout {
            spacing: 0
            
            Sidebar {
                Layout.fillHeight: true
                userRole: loginVM.currentUserRole // Pass role
                onNavigate: function(screen) {
                    if (screen === "dashboard") contentStack.replace(dashboardView)
                    else if (screen === "students") contentStack.replace(studentsView)
                    else if (screen === "dorms") contentStack.replace(dormsView)     // Updated
                    else if (screen === "rooms") contentStack.replace(roomsView)     // Updated
                    else if (screen === "admins") contentStack.replace(adminsView)   // Added
                }
                onLogout: stackView.replace(loginScreen)
            }

            StackView {
                id: contentStack
                Layout.fillWidth: true
                Layout.fillHeight: true
                initialItem: dashboardView
                replaceEnter: null
                replaceExit: null
            }
        }
    }

    Component {
        id: dashboardView
        DashboardScreen {
            viewModel: dashboardVM
        }
    }

    Component {
        id: studentsView
        StudentsScreen {
            viewModel: studentsVM
        }
    }

    Component {
        id: dormsView
        DormsScreen {
            viewModel: dormsVM
        }
    }

    Component {
        id: roomsView
        RoomsScreen {
            viewModel: roomsVM
        }
    }

    Component {
        id: adminsView
        AdminsScreen {
            viewModel: adminsVM
        }
    }
    
    Connections {
        target: loginVM
        function onLoginSuccess() {
            dashboardVM.refreshStats()
            studentsVM.loadStudents()
            dormsVM.loadDorms() // Added
            roomsVM.loadData()  // Added
            stackView.replace(mainAppScreen)
        }
    }
}
