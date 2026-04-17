#ifndef ROOMREPOSITORY_H
#define ROOMREPOSITORY_H

#include "../Models/Room.h"
#include <QList>

class RoomRepository {
public:
    explicit RoomRepository(const QString& filename = "rooms.json");
    
    QList<Room> getAll() const;
    Room getByUuid(const QString& uuid) const;
    void add(const Room& room);
    void update(const Room& room);
    void remove(const QString& uuid);
    void save();
    void load();

private:
    QString m_filename;
    QList<Room> m_rooms;
};

#endif // ROOMREPOSITORY_H
