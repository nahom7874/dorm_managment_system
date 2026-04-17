#include "RoomRepository.h"
#include "../Utils/JsonHelper.h"
#include <QJsonArray>

RoomRepository::RoomRepository(const QString& filename) 
    : m_filename(filename) {
    load();
}

QList<Room> RoomRepository::getAll() const {
    return m_rooms;
}

Room RoomRepository::getByUuid(const QString& uuid) const {
    for (const auto& r : m_rooms) {
        if (r.uuid == uuid) return r;
    }
    return Room();
}

void RoomRepository::add(const Room& room) {
    m_rooms.append(room);
    save();
}

void RoomRepository::update(const Room& room) {
    for (int i = 0; i < m_rooms.size(); ++i) {
        if (m_rooms[i].uuid == room.uuid) {
            m_rooms[i] = room;
            save();
            return;
        }
    }
}

void RoomRepository::remove(const QString& uuid) {
    for (int i = 0; i < m_rooms.size(); ++i) {
        if (m_rooms[i].uuid == uuid) {
            m_rooms.removeAt(i);
            save();
            return;
        }
    }
}

void RoomRepository::save() {
    QJsonArray array;
    for (const auto& r : m_rooms) {
        array.append(r.toJson());
    }
    
    QJsonObject root;
    root["rooms"] = array;
    JsonHelper::save(m_filename, root);
}

void RoomRepository::load() {
    m_rooms.clear();
    QJsonObject root = JsonHelper::load(m_filename);
    if (root.contains("rooms")) {
        QJsonArray array = root["rooms"].toArray();
        for (const auto& val : array) {
            m_rooms.append(Room::fromJson(val.toObject()));
        }
    }
}
