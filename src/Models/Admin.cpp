#include "Admin.h"

Admin Admin::fromJson(const QJsonObject& json) {
    Admin a;
    a.uuid = json["uuid"].toString();
    a.username = json["username"].toString();
    a.passwordHash = json["passwordHash"].toString();
    a.role = json["role"].toString();
    a.disabled = json["disabled"].toBool();
    return a;
}

QJsonObject Admin::toJson() const {
    QJsonObject json;
    json["uuid"] = uuid;
    json["username"] = username;
    json["passwordHash"] = passwordHash;
    json["role"] = role;
    json["disabled"] = disabled;
    return json;
}
