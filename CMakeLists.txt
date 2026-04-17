cmake_minimum_required(VERSION 3.16)

project(DormManager VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.2 REQUIRED COMPONENTS Quick)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

add_executable(DormManager
    src/main.cpp
    src/Resources/qml.qrc
    src/Services/UuidService.cpp
    src/Services/CryptoService.cpp
    src/Utils/JsonHelper.cpp
    src/Utils/Seeder.cpp
    src/Models/Violation.cpp
    src/Models/Student.cpp
    src/Models/Dorm.cpp
    src/Models/Room.cpp
    src/Models/Admin.cpp
    src/Repositories/StudentRepository.cpp
    src/Repositories/DormRepository.cpp
    src/Repositories/RoomRepository.cpp
    src/Repositories/RoomRepository.cpp
    src/Repositories/AdminRepository.cpp
    src/Services/AuthService.cpp
    src/Services/AllocationService.cpp
    src/ViewModels/LoginViewModel.cpp
    src/ViewModels/DashboardViewModel.cpp
    src/ViewModels/StudentsViewModel.cpp
    src/ViewModels/DormsViewModel.cpp
    src/ViewModels/RoomsViewModel.cpp
    src/ViewModels/AdminsViewModel.cpp
)

target_link_libraries(DormManager
    PRIVATE Qt6::Quick
)
