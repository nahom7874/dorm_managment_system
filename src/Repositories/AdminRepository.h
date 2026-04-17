#ifndef ADMINREPOSITORY_H
#define ADMINREPOSITORY_H

#include "../Models/Admin.h"
#include <QList>

class AdminRepository {
public:
    explicit AdminRepository(const QString& filename = "admins.json");
    
    QList<Admin> getAll() const;
    Admin getByUuid(const QString& uuid) const;
    Admin getByUsername(const QString& username) const;
    void add(const Admin& admin);
    void update(const Admin& admin);
    void remove(const QString& uuid);
    void save();
    void load();

private:
    QString m_filename;
    QList<Admin> m_admins;
};

#endif // ADMINREPOSITORY_H
