#ifndef STUDENTREPOSITORY_H
#define STUDENTREPOSITORY_H

#include "../Models/Student.h"
#include <QList>

class StudentRepository {
public:
    explicit StudentRepository(const QString& filename = "students.json");
    
    QList<Student> getAll() const;
    Student getByUuid(const QString& uuid) const;
    void add(const Student& student);
    void update(const Student& student);
    void remove(const QString& uuid);
    void save();
    void load();

private:
    QString m_filename;
    QList<Student> m_students;
};

#endif // STUDENTREPOSITORY_H
