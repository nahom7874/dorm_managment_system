#include "Room.h"

Room Room::fromJson(const QJsonObject& json) {
    Room r;
    r.uuid = json["uuid"].toString();
    r.dormUuid = json["dormUuid"].toString();
    r.roomNumber = json["roomNumber"].toString();
    r.floor = json["floor"].toInt();
    r.numberOfBeds = json["numberOfBeds"].toInt();
    
    QJsonArray studentsArray = json["occupiedStudentUuids"].toArray();
    for (const auto& val : studentsArray) {
        r.occupiedStudentUuids.append(val.toString());
    }
    return r;
}

QJsonObject Room::toJson() const {
    QJsonObject json;
    json["uuid"] = uuid;
    json["dormUuid"] = dormUuid;
    json["roomNumber"] = roomNumber;
    json["floor"] = floor;
    json["numberOfBeds"] = numberOfBeds;
    
    QJsonArray studentsArray;
    for (const auto& id : occupiedStudentUuids) {
        studentsArray.append(id);
    }
    json["occupiedStudentUuids"] = studentsArray;
    
    return json;
}
