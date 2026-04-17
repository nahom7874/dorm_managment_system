#include "Seeder.h"
#include "../Services/UuidService.h"
#include <QDebug>
#include <random>

void Seeder::seed(StudentRepository& studentRepo, DormRepository& dormRepo, RoomRepository& roomRepo, AllocationService& allocationService) {
    if (!studentRepo.getAll().isEmpty() || !dormRepo.getAll().isEmpty()) {
        qDebug() << "Data already exists. Skipping seed.";
        return;
    }

    qDebug() << "Seeding initial data...";
    seedDormsAndRooms(dormRepo, roomRepo);
    
    // Refresh rooms for student allocation
    QList<Room> allRooms = roomRepo.getAll();
    seedStudents(studentRepo, allocationService, allRooms);
    
    qDebug() << "Seeding complete.";
}

void Seeder::seedDormsAndRooms(DormRepository& dormRepo, RoomRepository& roomRepo) {
    struct DormInfo { QString name; QString gender; QString location; };
    QList<DormInfo> dorms = {
        {"Saba Bldg", "male", "4K Campus"},
        {"Art Bldg", "mixed", "Art Campus"},
        {"502 Bldg", "female", "6K Campus"}
    };

    for (const auto& info : dorms) {
        Dorm d;
        d.uuid = UuidService::generateUuid();
        d.name = info.name;
        d.gender = info.gender;
        d.location = info.location;
        dormRepo.add(d);

        // Create Rooms for this Dorm
        for (int floor = 0; floor <= 2; ++floor) {
            for (int r = 1; r <= 5; ++r) {
                Room room;
                room.uuid = UuidService::generateUuid();
                room.dormUuid = d.uuid;
                room.roomNumber = QString("%1%2%3").arg(floor).arg(0).arg(r);
                room.floor = floor;
                room.numberOfBeds = (r % 2 == 0) ? 2 : 4; // Mix of 2 and 4 beds
                roomRepo.add(room);
            }
        }
    }
}

void Seeder::seedStudents(StudentRepository& studentRepo, AllocationService& allocationService, const QList<Room>& rooms) {
    struct StudentGen { QString name; QString gender; QString dept; int year; QString type; };
    QList<StudentGen> students = {
        {"Abebe Bikila", "Male", "Computer Science", 1, "Regular"},
        {"Mulu Solomon", "Female", "Medicine", 2, "Self-Sponsored"},
        {"Almaz Ayana", "Female", "Architecture", 3, "Regular"},
        {"Derartu Tulu", "Female", "Business", 1, "Regular"},
        {"Haile Gebrselassie", "Male", "Electrical Engineering", 4, "Self-Sponsored"},
        {"Tirunesh Dibaba", "Female", "Computer Science", 1, "Regular"},
        {"Kenenisa Bekele", "Male", "Medicine", 5, "Regular"},
        {"Meseret Defar", "Female", "Business", 2, "Self-Sponsored"},
        {"Sileshi Sihine", "Male", "Architecture", 3, "Regular"},
        {"Genzebe Dibaba", "Female", "Electrical Engineering", 4, "Regular"}
    };

    for (const auto& sInfo : students) {
        Student s;
        s.uuid = UuidService::generateUuid();
        s.fullName = sInfo.name;
        s.gender = sInfo.gender;
        s.department = sInfo.dept;
        s.year = sInfo.year;
        s.admissionType = sInfo.type;
        s.phone = "555-0100";
        s.originLocation = "City Center";
        
        studentRepo.add(s);

        // Try to allocate to a compatible room
        QString error;
        for (const auto& room : rooms) {
            if (allocationService.allocateStudent(s.uuid, room.uuid, error)) {
                break; // Assigned
            }
        }
    }
}
