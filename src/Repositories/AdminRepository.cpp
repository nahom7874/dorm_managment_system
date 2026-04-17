#include "AdminRepository.h"
#include "../Utils/JsonHelper.h"
#include <QJsonArray>

AdminRepository::AdminRepository(const QString& filename) 
    : m_filename(filename) {
    load();
}

QList<Admin> AdminRepository::getAll() const {
    return m_admins;
}

Admin AdminRepository::getByUuid(const QString& uuid) const {
    for (const auto& a : m_admins) {
        if (a.uuid == uuid) return a;
    }
    return Admin();
}

Admin AdminRepository::getByUsername(const QString& username) const {
    for (const auto& a : m_admins) {
        if (a.username == username) return a;
    }
    return Admin();
}

void AdminRepository::add(const Admin& admin) {
    m_admins.append(admin);
    save();
}

void AdminRepository::update(const Admin& admin) {
    for (int i = 0; i < m_admins.size(); ++i) {
        if (m_admins[i].uuid == admin.uuid) {
            m_admins[i] = admin;
            save();
            return;
        }
    }
}

void AdminRepository::remove(const QString& uuid) {
    for (int i = 0; i < m_admins.size(); ++i) {
        if (m_admins[i].uuid == uuid) {
            m_admins.removeAt(i);
            save();
            return;
        }
    }
}

void AdminRepository::save() {
    QJsonArray array;
    for (const auto& a : m_admins) {
        array.append(a.toJson());
    }
    
    QJsonObject root;
    root["admins"] = array;
    JsonHelper::save(m_filename, root);
}

void AdminRepository::load() {
    m_admins.clear();
    QJsonObject root = JsonHelper::load(m_filename);
    if (root.contains("admins")) {
        QJsonArray array = root["admins"].toArray();
        for (const auto& val : array) {
            m_admins.append(Admin::fromJson(val.toObject()));
        }
    }
}
