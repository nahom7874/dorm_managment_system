#include "AuthService.h"
#include "UuidService.h"

AuthService::AuthService(AdminRepository& adminRepo)
    : m_adminRepo(adminRepo) {}

bool AuthService::isFirstRun() const {
    return m_adminRepo.getAll().isEmpty();
}

void AuthService::createSuperAdmin(const QString& username, const QString& password) {
    if (!isFirstRun()) return;

    Admin admin;
    admin.uuid = UuidService::generateUuid();
    admin.username = username;
    admin.passwordHash = CryptoService::hashPassword(password);
    admin.role = "superadmin";
    admin.disabled = false;

    m_adminRepo.add(admin);
}

bool AuthService::login(const QString& username, const QString& password) {
    Admin admin = m_adminRepo.getByUsername(username);
    if (admin.uuid.isEmpty()) return false;
    if (admin.disabled) return false;

    QString hash = CryptoService::hashPassword(password);
    if (admin.passwordHash == hash) {
        m_currentUser = admin;
        return true;
    }
    return false;
}

Admin* AuthService::currentUser() {
    if (m_currentUser.uuid.isEmpty()) return nullptr;
    return &m_currentUser;
}

void AuthService::logout() {
    m_currentUser = Admin();
}
