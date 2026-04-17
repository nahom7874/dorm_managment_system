#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QDebug>
#include <QJsonObject>
#include <QQmlContext>
#include "Services/UuidService.h"
#include "Services/CryptoService.h"
#include "Utils/JsonHelper.h"
#include "Utils/Seeder.h" // Added
#include "Repositories/StudentRepository.h"
#include "Repositories/AdminRepository.h"
#include "Repositories/DormRepository.h"
#include "Repositories/RoomRepository.h"
#include "Services/AllocationService.h" // Added
#include "Services/AuthService.h"
#include "ViewModels/LoginViewModel.h"
#include "ViewModels/DashboardViewModel.h"
#include "ViewModels/StudentsViewModel.h"
#include "ViewModels/DormsViewModel.h" // Added
#include "ViewModels/RoomsViewModel.h" // Added
#include "ViewModels/AdminsViewModel.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;
    // Dependencies
    static AdminRepository adminRepo; 
    static StudentRepository studentRepo; 
    static DormRepository dormRepo;       
    static RoomRepository roomRepo;      
    
    static AllocationService allocationService(studentRepo, roomRepo, dormRepo); // Added

    static AuthService authService(adminRepo);
    static LoginViewModel loginViewModel(authService);
    static DashboardViewModel dashboardViewModel(studentRepo, roomRepo);
    static StudentsViewModel studentsViewModel(studentRepo, allocationService); // Updated
    static DormsViewModel dormsViewModel(dormRepo);           // Added
    static RoomsViewModel roomsViewModel(roomRepo, dormRepo); // Added
    static AdminsViewModel adminsViewModel(adminRepo, authService);

    // Seed Data if empty
    Seeder::seed(studentRepo, dormRepo, roomRepo, allocationService);
    
    // Inject into QML
    engine.rootContext()->setContextProperty("loginViewModel", &loginViewModel);
    engine.rootContext()->setContextProperty("dashboardViewModel", &dashboardViewModel);
    engine.rootContext()->setContextProperty("studentsViewModel", &studentsViewModel);
    engine.rootContext()->setContextProperty("dormsViewModel", &dormsViewModel); // Added
    engine.rootContext()->setContextProperty("roomsViewModel", &roomsViewModel); // Added
    engine.rootContext()->setContextProperty("adminsViewModel", &adminsViewModel);

    const QUrl url(u"qrc:/main.qml"_qs);
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
                     &app, [url](QObject *obj, const QUrl &objUrl) {
        if (!obj && url == objUrl)
            QCoreApplication::exit(-1);
    }, Qt::QueuedConnection);
    engine.load(url);
    // Verification complete. code removed.

    return app.exec();
}
