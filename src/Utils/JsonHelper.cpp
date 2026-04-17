#include "JsonHelper.h"
#include "../Services/CryptoService.h"
#include <QDir>
#include <QStandardPaths>

void JsonHelper::save(const QString& filename, const QJsonObject& json) {
    QJsonDocument doc(json);
    QByteArray data = doc.toJson();
    QByteArray encryptedData = CryptoService::encrypt(data);
    
    // Ensure data directory exists
    // For simplicity in this project, we'll store in the working directory or a "data" subdir
    // But to match specs which say "/data", let's make a relative data dir
    if (!QDir("data").exists()) {
        QDir().mkdir("data");
    }
    
    QFile file("data/" + filename);
    if (file.open(QIODevice::WriteOnly)) {
        file.write(encryptedData);
        file.close();
    }
}

QJsonObject JsonHelper::load(const QString& filename) {
    QFile file("data/" + filename);
    if (!file.open(QIODevice::ReadOnly)) {
        return QJsonObject();
    }
    
    QByteArray encryptedData = file.readAll();
    file.close();
    
    QByteArray decryptedData = CryptoService::decrypt(encryptedData);
    QJsonDocument doc = QJsonDocument::fromJson(decryptedData);
    return doc.object();
}
