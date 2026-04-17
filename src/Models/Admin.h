#ifndef ADMIN_H
#define ADMIN_H

#include <QString>
#include <QJsonObject>

struct Admin {
    QString uuid;
    QString username;
    QString passwordHash;
    QString role; // admin, superadmin
    bool disabled;

    static Admin fromJson(const QJsonObject& json);
    QJsonObject toJson() const;
};

#endif // ADMIN_H
