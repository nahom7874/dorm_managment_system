#ifndef ADMINSVIEWMODEL_H
#define ADMINSVIEWMODEL_H

#include <QObject>
#include <QVariantList>
#include "../Repositories/AdminRepository.h"
#include "../Services/AuthService.h"

class AdminsViewModel : public QObject {
    Q_OBJECT
    Q_PROPERTY(QVariantList admins READ admins NOTIFY adminsChanged)
    Q_PROPERTY(QString errorMessage READ errorMessage NOTIFY errorMessageChanged)
    Q_PROPERTY(QString searchQuery READ searchQuery WRITE setSearchQuery NOTIFY searchQueryChanged)

public:
    explicit AdminsViewModel(AdminRepository& adminRepo, AuthService& authService, QObject* parent = nullptr);

    QVariantList admins() const;
    QString errorMessage() const;
    QString searchQuery() const;
    void setSearchQuery(const QString& query);

    Q_INVOKABLE void addAdmin(const QString& username, const QString& password, bool isSuper);
    Q_INVOKABLE void updateAdmin(const QString& uuid, const QString& username, const QString& password, bool isSuper);
    Q_INVOKABLE void toggleStatus(const QString& uuid);
    Q_INVOKABLE void deleteAdmin(const QString& uuid);
    Q_INVOKABLE void clearError();

signals:
    void adminsChanged();
    void errorMessageChanged();
    void searchQueryChanged();
    void adminOperationError(const QString& message);

private:
    AdminRepository& m_adminRepo;
    AuthService& m_authService;
    QString m_errorMessage;
    QString m_searchQuery;
};

#endif // ADMINSVIEWMODEL_H
