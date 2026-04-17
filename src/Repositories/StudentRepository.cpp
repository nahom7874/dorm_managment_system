#include "StudentRepository.h"
#include "../Utils/JsonHelper.h"
#include <QJsonArray>

StudentRepository::StudentRepository(const QString& filename) 
    : m_filename(filename) {
    load();
}

QList<Student> StudentRepository::getAll() const {
    return m_students;
}

Student StudentRepository::getByUuid(const QString& uuid) const {
    for (const auto& s : m_students) {
        if (s.uuid == uuid) return s;
    }
    return Student(); // Return empty/invalid
}

void StudentRepository::add(const Student& student) {
    m_students.append(student);
    save();
}

void StudentRepository::update(const Student& student) {
    for (int i = 0; i < m_students.size(); ++i) {
        if (m_students[i].uuid == student.uuid) {
            m_students[i] = student;
            save();
            return;
        }
    }
}

void StudentRepository::remove(const QString& uuid) {
    for (int i = 0; i < m_students.size(); ++i) {
        if (m_students[i].uuid == uuid) {
            m_students.removeAt(i);
            save();
            return;
        }
    }
}

void StudentRepository::save() {
    QJsonArray array;
    for (const auto& s : m_students) {
        array.append(s.toJson());
    }
    
    QJsonObject root;
    root["students"] = array;
    JsonHelper::save(m_filename, root);
}

void StudentRepository::load() {
    m_students.clear();
    QJsonObject root = JsonHelper::load(m_filename);
    if (root.contains("students")) {
        QJsonArray array = root["students"].toArray();
        for (const auto& val : array) {
            m_students.append(Student::fromJson(val.toObject()));
        }
    }
}
