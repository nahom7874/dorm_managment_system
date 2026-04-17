#include "CryptoService.h"

// Simple key for academic demonstration
const char* CryptoService::ENCRYPTION_KEY = "DormManagerSecretKey";

QString CryptoService::hashPassword(const QString& password) {
    QByteArray hash = QCryptographicHash::hash(password.toUtf8(), QCryptographicHash::Sha256);
    return QString(hash.toHex());
}

QByteArray CryptoService::encrypt(const QByteArray& data) {
    if (!ENCRYPT_JSON_FILES) return data;
    
    QByteArray result = data;
    const char* key = ENCRYPTION_KEY;
    int keyLen = strlen(key);
    
    for (int i = 0; i < result.size(); ++i) {
        result[i] = result[i] ^ key[i % keyLen];
    }
    return result.toBase64();
}

QByteArray CryptoService::decrypt(const QByteArray& data) {
    if (!ENCRYPT_JSON_FILES) return data;
    
    QByteArray result = QByteArray::fromBase64(data);
    const char* key = ENCRYPTION_KEY;
    int keyLen = strlen(key);
    
    for (int i = 0; i < result.size(); ++i) {
        result[i] = result[i] ^ key[i % keyLen];
    }
    return result;
}
