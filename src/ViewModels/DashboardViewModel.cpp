#include "DashboardViewModel.h"

DashboardViewModel::DashboardViewModel(StudentRepository& studentRepo, RoomRepository& roomRepo, QObject* parent)
    : QObject(parent), m_studentRepo(studentRepo), m_roomRepo(roomRepo) {}

int DashboardViewModel::totalStudents() const {
    return m_studentRepo.getAll().size();
}

int DashboardViewModel::totalRooms() const {
    return m_roomRepo.getAll().size();
}

int DashboardViewModel::totalCapacity() const {
    int capacity = 0;
    for (const auto& room : m_roomRepo.getAll()) {
        capacity += room.numberOfBeds;
    }
    return capacity;
}

bool DashboardViewModel::enableViolations() const {
    return m_enableViolations;
}

void DashboardViewModel::setEnableViolations(bool enable) {
    if (m_enableViolations != enable) {
        m_enableViolations = enable;
        emit enableViolationsChanged();
    }
}

void DashboardViewModel::refreshStats() {
    emit statsChanged();
}
