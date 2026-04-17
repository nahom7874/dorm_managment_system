#include "AdminsViewModel.h"
#include "../Services/UuidService.h"
#include "../Services/CryptoService.h"
#include "../Models/Admin.h"
#include <QDebug>

AdminsViewModel::AdminsViewModel(AdminRepository& adminRepo, AuthService& authService, QObject* parent)
    : QObject(parent), m_adminRepo(adminRepo), m_authService(authService) {}

QVariantList AdminsViewModel::admins() const {
    QVariantList list;
    Admin* currentUser = m_authService.currentUser();
    if (!currentUser || currentUser->role != "superadmin") {
        return list; 
    }

    QString query = m_searchQuery.trimmed().toLower();
    
    for (const auto& admin : m_adminRepo.getAll()) {
        if (!query.isEmpty() && !admin.username.toLower().contains(query)) {
            continue;
        }

        QVariantMap map;
        map["uuid"] = admin.uuid;
        map["username"] = admin.username;
        map["role"] = admin.role;
        map["disabled"] = admin.disabled;
        list.append(map);
    }
    return list;
}

QString AdminsViewModel::errorMessage() const {
    return m_errorMessage;
}

QString AdminsViewModel::searchQuery() const {
    return m_searchQuery;
}

void AdminsViewModel::setSearchQuery(const QString& query) {
    if (m_searchQuery != query) {
        m_searchQuery = query;
        emit searchQueryChanged();
        emit adminsChanged();
    }
}

void AdminsViewModel::addAdmin(const QString& username, const QString& password, bool isSuper) {
    m_errorMessage = "";
    emit errorMessageChanged();

    Admin* currentUser = m_authService.currentUser();
    if (!currentUser || currentUser->role != "superadmin") {
        m_errorMessage = "Permission denied: Only superadmin can add admins.";
        emit errorMessageChanged();
        emit adminOperationError(m_errorMessage);
        return;
    }

    if (username.trimmed().isEmpty() || password.trimmed().isEmpty()) {
        m_errorMessage = "Username and password are required.";
        emit errorMessageChanged();
        return;
    }

    if (m_adminRepo.getByUsername(username).uuid != "") {
        m_errorMessage = "Username already exists.";
        emit errorMessageChanged();
        emit adminOperationError(m_errorMessage);
        return;
    }

    Admin newAdmin;
    newAdmin.uuid = UuidService::generateUuid();
    newAdmin.username = username;
    newAdmin.passwordHash = CryptoService::hashPassword(password);
    newAdmin.role = isSuper ? "superadmin" : "admin";
    newAdmin.disabled = false;

    m_adminRepo.add(newAdmin);
    emit adminsChanged();
}

void AdminsViewModel::updateAdmin(const QString& uuid, const QString& username, const QString& password, bool isSuper) {
    m_errorMessage = "";
    emit errorMessageChanged();

    Admin* currentUser = m_authService.currentUser();
    if (!currentUser || currentUser->role != "superadmin") {
        m_errorMessage = "Permission denied.";
        emit errorMessageChanged();
        return;
    }

    if (username.trimmed().isEmpty()) {
        m_errorMessage = "Username cannot be empty.";
        emit errorMessageChanged();
        return;
    }

    Admin existing = m_adminRepo.getByUsername(username);
    if (!existing.uuid.isEmpty() && existing.uuid != uuid) {
        m_errorMessage = "Username already exists.";
        emit errorMessageChanged();
        return;
    }

    Admin admin = m_adminRepo.getByUuid(uuid);
    if (admin.uuid.isEmpty()) return;

    admin.username = username;
    if (!password.isEmpty()) {
        admin.passwordHash = CryptoService::hashPassword(password);
    }
    
    admin.role = isSuper ? "superadmin" : "admin";

    m_adminRepo.update(admin);
    emit adminsChanged();
}

void AdminsViewModel::toggleStatus(const QString& uuid) {
    m_errorMessage = "";
    emit errorMessageChanged();

    Admin* currentUser = m_authService.currentUser();
    if (!currentUser || currentUser->role != "superadmin") {
        m_errorMessage = "Permission denied.";
        emit errorMessageChanged();
        return;
    }

    if (currentUser->uuid == uuid) {
         m_errorMessage = "Cannot disable your own account.";
         emit errorMessageChanged();
         return;
    }

    Admin admin = m_adminRepo.getByUuid(uuid);
    if (admin.uuid.isEmpty()) return;

    admin.disabled = !admin.disabled;
    m_adminRepo.update(admin);
    emit adminsChanged();
}

void AdminsViewModel::deleteAdmin(const QString& uuid) {
    m_errorMessage = "";
    emit errorMessageChanged();

    Admin* currentUser = m_authService.currentUser();
    if (!currentUser || currentUser->role != "superadmin") {
        m_errorMessage = "Permission denied.";
        emit errorMessageChanged();
        return;
    }

    if (currentUser->uuid == uuid) {
         m_errorMessage = "Cannot delete your own account.";
         emit errorMessageChanged();
         return;
    }

    m_adminRepo.remove(uuid);
    emit adminsChanged();
}

void AdminsViewModel::clearError() {
    m_errorMessage = "";
    emit errorMessageChanged();
}
