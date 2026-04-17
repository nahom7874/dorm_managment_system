#include "Dorm.h"

Dorm Dorm::fromJson(const QJsonObject& json) {
    Dorm d;
    d.uuid = json["uuid"].toString();
    d.name = json["name"].toString();
    d.gender = json["gender"].toString();
    d.location = json["location"].toString();
    return d;
}

QJsonObject Dorm::toJson() const {
    QJsonObject json;
    json["uuid"] = uuid;
    json["name"] = name;
    json["gender"] = gender;
    json["location"] = location;
    return json;
}
