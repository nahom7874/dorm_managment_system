#ifndef DORMSVIEWMODEL_H
#define DORMSVIEWMODEL_H

#include <QObject>
#include <QVariantList>
#include "../Repositories/DormRepository.h"
#include "../Services/UuidService.h"

class DormsViewModel : public QObject {
    Q_OBJECT
    Q_PROPERTY(QVariantList dorms READ dorms NOTIFY dormsChanged)
    Q_PROPERTY(QString errorMessage READ errorMessage NOTIFY errorMessageChanged)
    Q_PROPERTY(QString searchQuery READ searchQuery WRITE setSearchQuery NOTIFY searchQueryChanged)
    Q_PROPERTY(QString filterGender READ filterGender WRITE setFilterGender NOTIFY filterGenderChanged)

public:
    explicit DormsViewModel(DormRepository& dormRepo, QObject* parent = nullptr);

    QVariantList dorms() const;
    QString errorMessage() const;
    QString searchQuery() const;
    void setSearchQuery(const QString& query);
    QString filterGender() const;
    void setFilterGender(const QString& gender);

    Q_INVOKABLE void loadDorms();
    Q_INVOKABLE void addDorm(const QString& name, const QString& gender, const QString& location);
    Q_INVOKABLE void updateDorm(const QString& uuid, const QString& name, const QString& gender, const QString& location);
    Q_INVOKABLE void deleteDorm(const QString& uuid);
    Q_INVOKABLE void clearError();

signals:
    void dormsChanged();
    void errorMessageChanged();
    void searchQueryChanged();
    void filterGenderChanged();
    void operationSuccess();

private:
    DormRepository& m_dormRepo;
    QString m_errorMessage;
    QString m_searchQuery;
    QString m_filterGender = "all";
};

#endif // DORMSVIEWMODEL_H
