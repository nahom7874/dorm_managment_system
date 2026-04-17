#include "AllocationService.h"

AllocationService::AllocationService(StudentRepository& studentRepo, RoomRepository& roomRepo, DormRepository& dormRepo)
    : m_studentRepo(studentRepo), m_roomRepo(roomRepo), m_dormRepo(dormRepo) {}

bool AllocationService::allocateStudent(const QString& studentUuid, const QString& roomUuid, QString& error) {
    Student student = m_studentRepo.getByUuid(studentUuid);
    if (student.uuid.isEmpty()) {
        error = "Student not found.";
        return false;
    }

    Room room = m_roomRepo.getByUuid(roomUuid);
    if (room.uuid.isEmpty()) {
        error = "Room not found.";
        return false;
    }

    // Check capacity
    if (room.occupiedStudentUuids.size() >= room.numberOfBeds) {
        error = "Room is full.";
        return false;
    }

    // Check gender consistency
    Dorm dorm = m_dormRepo.getByUuid(room.dormUuid);
    if (!dorm.uuid.isEmpty()) {
        if (dorm.gender != "mixed" && dorm.gender.toLower() != student.gender.toLower()) {
            error = "Dorm gender restriction violation.";
            return false;
        }
    }

    // If student already has a room, remove them from it first
    if (!student.assignedRoomUuid.isEmpty()) {
        QString oldRoomUuid = student.assignedRoomUuid;
        Room oldRoom = m_roomRepo.getByUuid(oldRoomUuid);
        if (!oldRoom.uuid.isEmpty()) {
            oldRoom.occupiedStudentUuids.removeAll(studentUuid);
            m_roomRepo.update(oldRoom);
        }
    }

    // Assign to new room
    student.assignedRoomUuid = roomUuid;
    room.occupiedStudentUuids.append(studentUuid);

    m_studentRepo.update(student);
    m_roomRepo.update(room);

    return true;
}

bool AllocationService::deallocateStudent(const QString& studentUuid, QString& error) {
    Student student = m_studentRepo.getByUuid(studentUuid);
    if (student.uuid.isEmpty()) {
        error = "Student not found.";
        return false;
    }

    if (student.assignedRoomUuid.isEmpty()) {
        return true; // Already not assigned
    }

    Room room = m_roomRepo.getByUuid(student.assignedRoomUuid);
    if (!room.uuid.isEmpty()) {
        room.occupiedStudentUuids.removeAll(studentUuid);
        m_roomRepo.update(room);
    }

    student.assignedRoomUuid = "";
    m_studentRepo.update(student);
    
    return true;
}

QList<Room> AllocationService::getAvailableRooms() const {
    QList<Room> available;
    for (const auto& room : m_roomRepo.getAll()) {
        if (room.occupiedStudentUuids.size() < room.numberOfBeds) {
            available.append(room);
        }
    }
    return available;
}

QString AllocationService::getDormUuidForRoom(const QString& roomUuid) const {
    Room room = m_roomRepo.getByUuid(roomUuid);
    return room.dormUuid;
}
