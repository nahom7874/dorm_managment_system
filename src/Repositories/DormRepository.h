#ifndef DORMREPOSITORY_H
#define DORMREPOSITORY_H

#include "../Models/Dorm.h"
#include <QList>

class DormRepository {
public:
    explicit DormRepository(const QString& filename = "dorms.json");
    
    QList<Dorm> getAll() const;
    Dorm getByUuid(const QString& uuid) const;
    void add(const Dorm& dorm);
    void update(const Dorm& dorm);
    void remove(const QString& uuid);
    void save();
    void load();

private:
    QString m_filename;
    QList<Dorm> m_dorms;
};

#endif // DORMREPOSITORY_H
