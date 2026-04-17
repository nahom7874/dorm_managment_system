#ifndef ROOM_H
#define ROOM_H

#include <QString>
#include <QJsonObject>
#include <QJsonArray>
#include <QList>

struct Room {
    QString uuid;
    QString dormUuid;
    QString roomNumber;
    int floor;
    int numberOfBeds;
    QList<QString> occupiedStudentUuids;

    static Room fromJson(const QJsonObject& json);
    QJsonObject toJson() const;
};

#endif // ROOM_H
