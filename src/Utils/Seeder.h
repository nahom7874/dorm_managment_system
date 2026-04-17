#ifndef SEEDER_H
#define SEEDER_H

#include "../Repositories/StudentRepository.h"
#include "../Repositories/DormRepository.h"
#include "../Repositories/RoomRepository.h"
#include "../Services/AllocationService.h"

class Seeder {
public:
    static void seed(StudentRepository& studentRepo, DormRepository& dormRepo, RoomRepository& roomRepo, AllocationService& allocationService);

private:
    static void seedDormsAndRooms(DormRepository& dormRepo, RoomRepository& roomRepo);
    static void seedStudents(StudentRepository& studentRepo, AllocationService& allocationService, const QList<Room>& rooms);
};

#endif // SEEDER_H
