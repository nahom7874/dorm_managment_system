#include "Violation.h"
#include <QJsonValue>

Violation Violation::fromJson(const QJsonObject& json) {
    Violation v;
    v.uuid = json["uuid"].toString();
    v.timestamp = QDateTime::fromString(json["timestamp"].toString(), Qt::ISODate);
    v.note = json["note"].toString();
    v.createdByAdminUsername = json["createdByAdminUsername"].toString();
    return v;
}

QJsonObject Violation::toJson() const {
    QJsonObject json;
    json["uuid"] = uuid;
    json["timestamp"] = timestamp.toString(Qt::ISODate);
    json["note"] = note;
    json["createdByAdminUsername"] = createdByAdminUsername;
    return json;
}
