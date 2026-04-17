#ifndef DORM_H
#define DORM_H

#include <QString>
#include <QJsonObject>

struct Dorm {
    QString uuid;
    QString name;
    QString gender; // mixed, male, female
    QString location;

    static Dorm fromJson(const QJsonObject& json);
    QJsonObject toJson() const;
};

#endif // DORM_H
