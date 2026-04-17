#ifndef CRYPTOSERVICE_H
#define CRYPTOSERVICE_H

#include <QString>
#include <QByteArray>
#include <QCryptographicHash>

class CryptoService {
public:
    static const bool ENCRYPT_JSON_FILES = false;
    static const char* ENCRYPTION_KEY;

    static QString hashPassword(const QString& password);
    static QByteArray encrypt(const QByteArray& data);
    static QByteArray decrypt(const QByteArray& data);
};

#endif // CRYPTOSERVICE_H
