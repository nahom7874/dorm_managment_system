#ifndef STUDENT_H
#define STUDENT_H

#include <QString>
#include <QJsonObject>
#include <QJsonArray>
#include <QList>
#include "Violation.h"

struct Student {
    QString uuid;
    QString fullName;
    QString gender;
    QString department;
    int year;
    QString phone;
    QString originLocation;
    QString admissionType;
    QString assignedRoomUuid; // Null or empty if not assigned
    QList<Violation> violations;

    static Student fromJson(const QJsonObject& json);
    QJsonObject toJson() const;
};

#endif // STUDENT_H
