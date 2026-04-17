#include "Student.h"

Student Student::fromJson(const QJsonObject& json) {
    Student s;
    s.uuid = json["uuid"].toString();
    s.fullName = json["fullName"].toString();
    s.gender = json["gender"].toString();
    s.department = json["department"].toString();
    s.year = json["year"].toInt();
    s.phone = json["phone"].toString();
    s.originLocation = json["originLocation"].toString();
    s.admissionType = json["admissionType"].toString();
    s.assignedRoomUuid = json["assignedRoomUuid"].toString();

    QJsonArray violationsArray = json["violations"].toArray();
    for (const auto& vVal : violationsArray) {
        s.violations.append(Violation::fromJson(vVal.toObject()));
    }
    return s;
}

QJsonObject Student::toJson() const {
    QJsonObject json;
    json["uuid"] = uuid;
    json["fullName"] = fullName;
    json["gender"] = gender;
    json["department"] = department;
    json["year"] = year;
    json["phone"] = phone;
    json["originLocation"] = originLocation;
    json["admissionType"] = admissionType;
    json["assignedRoomUuid"] = assignedRoomUuid;

    QJsonArray violationsArray;
    for (const auto& v : violations) {
        violationsArray.append(v.toJson());
    }
    json["violations"] = violationsArray;

    return json;
}
