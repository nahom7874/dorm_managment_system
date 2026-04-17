#ifndef AUTHSERVICE_H
#define AUTHSERVICE_H

#include "../Repositories/AdminRepository.h"
#include "../Services/CryptoService.h"
#include <QString>

class AuthService {
public:
    explicit AuthService(AdminRepository& adminRepo);

    bool isFirstRun() const;
    void createSuperAdmin(const QString& username, const QString& password);
    bool login(const QString& username, const QString& password);
    Admin* currentUser();
    void logout();

private:
    AdminRepository& m_adminRepo;
    Admin m_currentUser;
};

#endif // AUTHSERVICE_H
