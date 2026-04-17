#include "RoomsViewModel.h"

RoomsViewModel::RoomsViewModel(RoomRepository& roomRepo, DormRepository& dormRepo, QObject* parent)
    : QObject(parent), m_roomRepo(roomRepo), m_dormRepo(dormRepo), m_filterFloor(-1) {}

QVariantList RoomsViewModel::rooms() const {
    QVariantList list;
    auto dorms = m_dormRepo.getAll();
    auto rooms = m_roomRepo.getAll();
    QString query = m_searchQuery.trimmed().toLower();
    QString availFilter = m_filterAvailability.toLower();

    for (const auto& r : rooms) {
        // Dorm Name Find (also used for search)
        QString dormName = "Unknown";
        for (const auto& d : dorms) {
            if (d.uuid == r.dormUuid) {
                dormName = d.name;
                break;
            }
        }

        // Filter by Dorm
        if (!m_filterDormUuid.isEmpty() && r.dormUuid != m_filterDormUuid) continue;

        // Filter by Floor
        if (m_filterFloor != -1 && r.floor != m_filterFloor) continue;

        // Filter by Availability
        bool isFull = r.occupiedStudentUuids.size() >= r.numberOfBeds;
        if (availFilter == "available" && isFull) continue;
        if (availFilter == "full" && !isFull) continue;

        // Search Query
        if (!query.isEmpty()) {
            bool match = r.roomNumber.toLower().contains(query) ||
                         dormName.toLower().contains(query);
            if (!match) continue;
        }

        QVariantMap map;
        map["uuid"] = r.uuid;
        map["roomNumber"] = r.roomNumber;
        map["floor"] = r.floor;
        map["numberOfBeds"] = r.numberOfBeds;
        map["occupiedCount"] = r.occupiedStudentUuids.size();
        map["dormName"] = dormName;
        
        list.append(map);
    }
    return list;
}

QVariantList RoomsViewModel::dorms() const {
    QVariantList list;
    for (const auto& d : m_dormRepo.getAll()) {
        QVariantMap map;
        map["uuid"] = d.uuid;
        map["name"] = d.name;
        list.append(map);
    }
    return list;
}

QString RoomsViewModel::errorMessage() const {
    return m_errorMessage;
}

QString RoomsViewModel::searchQuery() const {
    return m_searchQuery;
}

void RoomsViewModel::setSearchQuery(const QString& query) {
    if (m_searchQuery != query) {
        m_searchQuery = query;
        emit searchQueryChanged();
        emit roomsChanged();
    }
}

QString RoomsViewModel::filterDormUuid() const {
    return m_filterDormUuid;
}

void RoomsViewModel::setFilterDormUuid(const QString& uuid) {
    if (m_filterDormUuid != uuid) {
        m_filterDormUuid = uuid;
        emit filterDormUuidChanged();
        emit roomsChanged();
    }
}

int RoomsViewModel::filterFloor() const {
    return m_filterFloor;
}

void RoomsViewModel::setFilterFloor(int floor) {
    if (m_filterFloor != floor) {
        m_filterFloor = floor;
        emit filterFloorChanged();
        emit roomsChanged();
    }
}

QString RoomsViewModel::filterAvailability() const {
    return m_filterAvailability;
}

void RoomsViewModel::setFilterAvailability(const QString& availability) {
    if (m_filterAvailability != availability) {
        m_filterAvailability = availability;
        emit filterAvailabilityChanged();
        emit roomsChanged();
    }
}

void RoomsViewModel::loadData() {
    emit roomsChanged();
    emit dormsChanged();
}

void RoomsViewModel::addRoom(const QString& dormUuid, const QString& roomNumber, int floor, int numberOfBeds) {
    m_errorMessage = "";
    emit errorMessageChanged();

    if (dormUuid.isEmpty() || roomNumber.trimmed().isEmpty()) {
        m_errorMessage = "Dorm and Room Number are required.";
        emit errorMessageChanged();
        return;
    }

    for (const auto& r : m_roomRepo.getAll()) {
        if (r.dormUuid == dormUuid && r.roomNumber == roomNumber) {
            m_errorMessage = "Room number already exists in this dorm.";
            emit errorMessageChanged();
            return;
        }
    }

    Room r;
    r.uuid = UuidService::generateUuid();
    r.dormUuid = dormUuid;
    r.roomNumber = roomNumber;
    r.floor = floor;
    r.numberOfBeds = numberOfBeds;
    
    m_roomRepo.add(r);
    emit roomsChanged();
    emit operationSuccess();
}

void RoomsViewModel::addRoomRange(const QString& dormUuid, int floor, int numberOfBeds, int startNumber, int endNumber) {
    m_errorMessage = "";
    emit errorMessageChanged();

    if (dormUuid.isEmpty()) {
        m_errorMessage = "Dorm selection is required.";
        emit errorMessageChanged();
        return;
    }

    if (startNumber > endNumber) {
        m_errorMessage = "Invalid range: Start number cannot be greater than end number.";
        emit errorMessageChanged();
        return;
    }

    // Duplicate check for entire range
    auto allRooms = m_roomRepo.getAll();
    for (int i = startNumber; i <= endNumber; ++i) {
        QString num = QString::number(i);
        for (const auto& existing : allRooms) {
            if (existing.dormUuid == dormUuid && existing.roomNumber == num) {
                m_errorMessage = "One or more rooms in the range already exist in this dorm.";
                emit errorMessageChanged();
                return;
            }
        }
    }

    for (int i = startNumber; i <= endNumber; ++i) {
        Room r;
        r.uuid = UuidService::generateUuid();
        r.dormUuid = dormUuid;
        r.roomNumber = QString::number(i);
        r.floor = floor;
        r.numberOfBeds = numberOfBeds;
        m_roomRepo.add(r);
    }
    
    emit roomsChanged();
    emit operationSuccess();
}

void RoomsViewModel::updateRoom(const QString& uuid, const QString& dormUuid, const QString& roomNumber, int floor, int numberOfBeds) {
    m_errorMessage = "";
    emit errorMessageChanged();

    if (dormUuid.isEmpty() || roomNumber.trimmed().isEmpty()) {
        m_errorMessage = "Dorm and Room Number are required.";
        emit errorMessageChanged();
        return;
    }

    for (const auto& r : m_roomRepo.getAll()) {
        if (r.dormUuid == dormUuid && r.roomNumber == roomNumber && r.uuid != uuid) {
            m_errorMessage = "Room number already exists in this dorm.";
            emit errorMessageChanged();
            return;
        }
    }

    Room r = m_roomRepo.getByUuid(uuid);
    if (r.uuid.isEmpty()) return;

    r.dormUuid = dormUuid;
    r.roomNumber = roomNumber;
    r.floor = floor;
    r.numberOfBeds = numberOfBeds;

    m_roomRepo.update(r);
    emit roomsChanged();
    emit operationSuccess();
}

void RoomsViewModel::deleteRoom(const QString& uuid) {
    m_roomRepo.remove(uuid);
    emit roomsChanged();
}

void RoomsViewModel::clearError() {
    m_errorMessage = "";
    emit errorMessageChanged();
}
