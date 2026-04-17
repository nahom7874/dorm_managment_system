#include "DormRepository.h"
#include "../Utils/JsonHelper.h"
#include <QJsonArray>

DormRepository::DormRepository(const QString& filename) 
    : m_filename(filename) {
    load();
}

QList<Dorm> DormRepository::getAll() const {
    return m_dorms;
}

Dorm DormRepository::getByUuid(const QString& uuid) const {
    for (const auto& d : m_dorms) {
        if (d.uuid == uuid) return d;
    }
    return Dorm();
}

void DormRepository::add(const Dorm& dorm) {
    m_dorms.append(dorm);
    save();
}

void DormRepository::update(const Dorm& dorm) {
    for (int i = 0; i < m_dorms.size(); ++i) {
        if (m_dorms[i].uuid == dorm.uuid) {
            m_dorms[i] = dorm;
            save();
            return;
        }
    }
}

void DormRepository::remove(const QString& uuid) {
    for (int i = 0; i < m_dorms.size(); ++i) {
        if (m_dorms[i].uuid == uuid) {
            m_dorms.removeAt(i);
            save();
            return;
        }
    }
}

void DormRepository::save() {
    QJsonArray array;
    for (const auto& d : m_dorms) {
        array.append(d.toJson());
    }
    
    QJsonObject root;
    root["dorms"] = array;
    JsonHelper::save(m_filename, root);
}

void DormRepository::load() {
    m_dorms.clear();
    QJsonObject root = JsonHelper::load(m_filename);
    if (root.contains("dorms")) {
        QJsonArray array = root["dorms"].toArray();
        for (const auto& val : array) {
            m_dorms.append(Dorm::fromJson(val.toObject()));
        }
    }
}
