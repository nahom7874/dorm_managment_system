#include "DormsViewModel.h"

DormsViewModel::DormsViewModel(DormRepository& dormRepo, QObject* parent)
    : QObject(parent), m_dormRepo(dormRepo) {}

QVariantList DormsViewModel::dorms() const {
    QVariantList list;
    QString query = m_searchQuery.trimmed().toLower();
    QString genderFilter = m_filterGender.toLower();

    for (const auto& d : m_dormRepo.getAll()) {
        // Gender Filter
        if (genderFilter != "all" && d.gender.toLower() != genderFilter) {
            continue;
        }

        // Search Query
        if (!query.isEmpty()) {
            bool match = d.name.toLower().contains(query) ||
                         d.location.toLower().contains(query);
            if (!match) continue;
        }

        QVariantMap map;
        map["uuid"] = d.uuid;
        map["name"] = d.name;
        map["gender"] = d.gender;
        map["location"] = d.location;
        list.append(map);
    }
    return list;
}

QString DormsViewModel::errorMessage() const {
    return m_errorMessage;
}

QString DormsViewModel::searchQuery() const {
    return m_searchQuery;
}

void DormsViewModel::setSearchQuery(const QString& query) {
    if (m_searchQuery != query) {
        m_searchQuery = query;
        emit searchQueryChanged();
        emit dormsChanged();
    }
}

QString DormsViewModel::filterGender() const {
    return m_filterGender;
}

void DormsViewModel::setFilterGender(const QString& gender) {
    if (m_filterGender != gender) {
        m_filterGender = gender;
        emit filterGenderChanged();
        emit dormsChanged();
    }
}

void DormsViewModel::loadDorms() {
    emit dormsChanged();
}

void DormsViewModel::addDorm(const QString& name, const QString& gender, const QString& location) {
    m_errorMessage = "";
    emit errorMessageChanged();

    if (name.trimmed().isEmpty() || location.trimmed().isEmpty()) {
        m_errorMessage = "Dorm Name and Location are required.";
        emit errorMessageChanged();
        return;
    }

    for (const auto& d : m_dormRepo.getAll()) {
        if (d.name == name && d.location == location) {
            m_errorMessage = "Dorm with this name and location already exists.";
            emit errorMessageChanged();
            return;
        }
    }

    Dorm d;
    d.uuid = UuidService::generateUuid();
    d.name = name;
    d.gender = gender;
    d.location = location;
    
    m_dormRepo.add(d);
    emit dormsChanged();
    emit operationSuccess();
}

void DormsViewModel::updateDorm(const QString& uuid, const QString& name, const QString& gender, const QString& location) {
    m_errorMessage = "";
    emit errorMessageChanged();

    if (name.trimmed().isEmpty() || location.trimmed().isEmpty()) {
        m_errorMessage = "Dorm Name and Location are required.";
        emit errorMessageChanged();
        return;
    }

    for (const auto& d : m_dormRepo.getAll()) {
        if (d.name == name && d.location == location && d.uuid != uuid) {
            m_errorMessage = "Dorm with this name and location already exists.";
            emit errorMessageChanged();
            return;
        }
    }

    Dorm d = m_dormRepo.getByUuid(uuid);
    if (d.uuid.isEmpty()) return;

    d.name = name;
    d.gender = gender;
    d.location = location;

    m_dormRepo.update(d);
    emit dormsChanged();
    emit operationSuccess();
}

void DormsViewModel::deleteDorm(const QString& uuid) {
    m_dormRepo.remove(uuid);
    emit dormsChanged();
}

void DormsViewModel::clearError() {
    m_errorMessage = "";
    emit errorMessageChanged();
}
