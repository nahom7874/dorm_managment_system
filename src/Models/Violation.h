#ifndef VIOLATION_H
#define VIOLATION_H

#include <QString>
#include <QJsonObject>
#include <QDateTime>

struct Violation {
    QString uuid;
    QDateTime timestamp;
    QString note;
    QString createdByAdminUsername;

    static Violation fromJson(const QJsonObject& json);
    QJsonObject toJson() const;
};

#endif // VIOLATION_H
