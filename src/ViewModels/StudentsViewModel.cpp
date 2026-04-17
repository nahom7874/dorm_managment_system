#include "StudentsViewModel.h"
#include "../Services/UuidService.h"
#include <QDateTime>

StudentsViewModel::StudentsViewModel(StudentRepository& studentRepo, AllocationService& allocationService, QObject* parent)
    : QObject(parent), m_studentRepo(studentRepo), m_allocationService(allocationService) {}

QVariantList StudentsViewModel::students() const {
    QVariantList list;
    QString query = m_searchQuery.trimmed().toLower();
    
    for (const auto& s : m_studentRepo.getAll()) {
        // Filter by Dorm
        if (!m_filterDormUuid.isEmpty()) {
            if (s.assignedRoomUuid.isEmpty()) continue;
            if (m_allocationService.getDormUuidForRoom(s.assignedRoomUuid) != m_filterDormUuid) continue;
        }

        if (!query.isEmpty()) {
            bool match = s.fullName.toLower().contains(query) ||
                         s.department.toLower().contains(query) ||
                         s.phone.toLower().contains(query) ||
                         s.originLocation.toLower().contains(query);
            if (!match) continue;
        }

        QVariantMap map;
        map["uuid"] = s.uuid;
        map["fullName"] = s.fullName;
        map["gender"] = s.gender;
        map["department"] = s.department;
        map["year"] = s.year;
        map["phone"] = s.phone;
        map["originLocation"] = s.originLocation;
        map["admissionType"] = s.admissionType;
        map["assignedRoomUuid"] = s.assignedRoomUuid;
        list.append(map);
    }
    return list;
}

QString StudentsViewModel::errorMessage() const {
    return m_errorMessage;
}

QString StudentsViewModel::searchQuery() const {
    return m_searchQuery;
}

void StudentsViewModel::setSearchQuery(const QString& query) {
    if (m_searchQuery != query) {
        m_searchQuery = query;
        emit searchQueryChanged();
        emit studentsChanged();
    }
}

QString StudentsViewModel::filterDormUuid() const {
    return m_filterDormUuid;
}

void StudentsViewModel::setFilterDormUuid(const QString& uuid) {
    if (m_filterDormUuid != uuid) {
        m_filterDormUuid = uuid;
        emit filterDormUuidChanged();
        emit studentsChanged();
        emit availableRoomsChanged(); // Also affects available rooms for assignment
    }
}

void StudentsViewModel::loadStudents() {
    emit studentsChanged();
}

void StudentsViewModel::addStudent(const QString& fullName, const QString& gender, const QString& department, int year, const QString& phone, const QString& origin, const QString& admissionType) {
    m_errorMessage = "";
    emit errorMessageChanged();

    if (fullName.trimmed().isEmpty()) {
        m_errorMessage = "Full Name is required.";
        emit errorMessageChanged();
        return;
    }

    Student s;
    s.uuid = UuidService::generateUuid();
    s.fullName = fullName;
    s.gender = gender;
    s.department = department;
    s.year = year;
    s.phone = phone;
    s.originLocation = origin;
    s.admissionType = admissionType;
    
    m_studentRepo.add(s);
    emit studentsChanged();
    emit operationSuccess();
}

void StudentsViewModel::updateStudent(const QString& uuid, const QString& fullName, const QString& gender, const QString& department, int year, const QString& phone, const QString& origin, const QString& admissionType) {
    m_errorMessage = "";
    emit errorMessageChanged();

    if (fullName.trimmed().isEmpty()) {
        m_errorMessage = "Full Name is required.";
        emit errorMessageChanged();
        return;
    }

    Student s = m_studentRepo.getByUuid(uuid);
    if (s.uuid.isEmpty()) return;

    s.fullName = fullName;
    s.gender = gender;
    s.department = department;
    s.year = year;
    s.phone = phone;
    s.originLocation = origin;
    s.admissionType = admissionType;

    m_studentRepo.update(s);
    emit studentsChanged();
    emit operationSuccess();
}

void StudentsViewModel::deleteStudent(const QString& uuid) {
    m_studentRepo.remove(uuid);
    emit studentsChanged();
}

QVariantList StudentsViewModel::availableRooms() const {
    QVariantList list;
    for (const auto& r : m_allocationService.getAvailableRooms()) {
        if (!m_filterDormUuid.isEmpty() && r.dormUuid != m_filterDormUuid) {
            continue;
        }

        QVariantMap map;
        map["uuid"] = r.uuid;
        map["dormUuid"] = r.dormUuid;
        map["roomNumber"] = r.roomNumber;
        map["numberOfBeds"] = r.numberOfBeds;
        map["occupiedCount"] = r.occupiedStudentUuids.size();
        list.append(map);
    }
    return list;
}

void StudentsViewModel::assignRoom(const QString& studentUuid, const QString& roomUuid) {
    QString error;
    if (m_allocationService.allocateStudent(studentUuid, roomUuid, error)) {
        emit studentsChanged();
        emit availableRoomsChanged();
        emit operationSuccess();
    } else {
        m_errorMessage = error;
        emit errorMessageChanged();
    }
}

void StudentsViewModel::deallocateStudent(const QString& studentUuid) {
    QString error;
    if (m_allocationService.deallocateStudent(studentUuid, error)) {
        emit studentsChanged();
        emit availableRoomsChanged();
        emit operationSuccess();
    } else {
        m_errorMessage = error;
        emit errorMessageChanged();
    }
}

void StudentsViewModel::addViolation(const QString& studentUuid, const QString& type, const QString& description, double fine) {
    Student student = m_studentRepo.getByUuid(studentUuid);
    if (student.uuid.isEmpty()) {
        m_errorMessage = "Student not found";
        emit errorMessageChanged();
        return;
    }

    Violation v;
    v.uuid = UuidService::generateUuid();
    v.timestamp = QDateTime::currentDateTime();
    v.note = type + ": " + description + " (Fine: " + QString::number(fine) + ")";
    
    v.createdByAdminUsername = "admin"; 

    student.violations.append(v);
    m_studentRepo.update(student);
    emit studentsChanged();
    emit operationSuccess();
}

void StudentsViewModel::clearError() {
    m_errorMessage = "";
    emit errorMessageChanged();
}
