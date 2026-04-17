#ifndef ALLOCATIONSERVICE_H
#define ALLOCATIONSERVICE_H

#include "../Repositories/StudentRepository.h"
#include "../Repositories/RoomRepository.h"
#include "../Repositories/DormRepository.h"

class AllocationService {
public:
    AllocationService(StudentRepository& studentRepo, RoomRepository& roomRepo, DormRepository& dormRepo);

    bool allocateStudent(const QString& studentUuid, const QString& roomUuid, QString& error);
    bool deallocateStudent(const QString& studentUuid, QString& error);
    QList<Room> getAvailableRooms() const;
    QString getDormUuidForRoom(const QString& roomUuid) const;

private:
    StudentRepository& m_studentRepo;
    RoomRepository& m_roomRepo;
    DormRepository& m_dormRepo;
};

#endif // ALLOCATIONSERVICE_H
