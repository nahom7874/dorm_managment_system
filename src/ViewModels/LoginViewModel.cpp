#include "LoginViewModel.h"

LoginViewModel::LoginViewModel(AuthService& authService, QObject* parent)
    : QObject(parent), m_authService(authService) {}

QString LoginViewModel::username() const { return m_username; }
void LoginViewModel::setUsername(const QString& username) {
    if (m_username != username) {
        m_username = username;
        emit usernameChanged();
    }
}

QString LoginViewModel::password() const { return m_password; }
void LoginViewModel::setPassword(const QString& password) {
    if (m_password != password) {
        m_password = password;
        emit passwordChanged();
    }
}

QString LoginViewModel::errorMessage() const { return m_errorMessage; }

bool LoginViewModel::isFirstRun() const {
    return m_authService.isFirstRun();
}

QString LoginViewModel::currentUserRole() const {
    Admin* user = m_authService.currentUser();
    return user ? user->role : "";
}

void LoginViewModel::login() {
    if (m_authService.login(m_username, m_password)) {
        m_errorMessage = "";
        emit errorMessageChanged();
        emit currentUserRoleChanged(); // Notify role change
        emit loginSuccess();
    } else {
        m_errorMessage = "Invalid credentials or account disabled.";
        emit errorMessageChanged();
    }
}

void LoginViewModel::createSuperAdmin() {
    if (m_username.isEmpty() || m_password.isEmpty()) {
        m_errorMessage = "Username and password cannot be empty.";
        emit errorMessageChanged();
        return;
    }
    
    m_authService.createSuperAdmin(m_username, m_password);
    
    // Auto-login after creation
    if (m_authService.login(m_username, m_password)) {
        emit currentUserRoleChanged();
        emit loginSuccess();
    } else {
         // Should not happen theoretically
        m_errorMessage = "Error creating admin.";
        emit errorMessageChanged();
    }
}
