#ifndef JSONHELPER_H
#define JSONHELPER_H

#include <QString>
#include <QJsonObject>
#include <QJsonDocument>
#include <QFile>

class JsonHelper {
public:
    static void save(const QString& filename, const QJsonObject& json);
    static QJsonObject load(const QString& filename);
};

#endif // JSONHELPER_H
