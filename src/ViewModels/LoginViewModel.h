#ifndef LOGINVIEWMODEL_H
#define LOGINVIEWMODEL_H

#include <QObject>
#include "../Services/AuthService.h"

class LoginViewModel : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString username READ username WRITE setUsername NOTIFY usernameChanged)
    Q_PROPERTY(QString password READ password WRITE setPassword NOTIFY passwordChanged)
    Q_PROPERTY(QString errorMessage READ errorMessage NOTIFY errorMessageChanged)
    Q_PROPERTY(bool isFirstRun READ isFirstRun NOTIFY isFirstRunChanged)
    Q_PROPERTY(QString currentUserRole READ currentUserRole NOTIFY currentUserRoleChanged)

public:
    explicit LoginViewModel(AuthService& authService, QObject* parent = nullptr);

    QString username() const;
    void setUsername(const QString& username);

    QString password() const;
    void setPassword(const QString& password);

    QString errorMessage() const;

    bool isFirstRun() const;
    QString currentUserRole() const; // Added getter

    Q_INVOKABLE void login();
    Q_INVOKABLE void createSuperAdmin();

signals:
    void usernameChanged();
    void passwordChanged();
    void errorMessageChanged();
    void isFirstRunChanged();
    void currentUserRoleChanged(); // Added
    void loginSuccess();

private:
    AuthService& m_authService;
    QString m_username;
    QString m_password;
    QString m_errorMessage;
};

#endif // LOGINVIEWMODEL_H
