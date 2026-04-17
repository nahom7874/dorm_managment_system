#ifndef STUDENTSVIEWMODEL_H
#define STUDENTSVIEWMODEL_H

#include <QObject>
#include <QVariantList>
#include "../Repositories/StudentRepository.h"
#include "../Services/AllocationService.h"

class StudentsViewModel : public QObject {
    Q_OBJECT
    Q_PROPERTY(QVariantList students READ students NOTIFY studentsChanged)
    Q_PROPERTY(QVariantList availableRooms READ availableRooms NOTIFY availableRoomsChanged)
    Q_PROPERTY(QString errorMessage READ errorMessage NOTIFY errorMessageChanged)
    Q_PROPERTY(QString searchQuery READ searchQuery WRITE setSearchQuery NOTIFY searchQueryChanged)
    Q_PROPERTY(QString filterDormUuid READ filterDormUuid WRITE setFilterDormUuid NOTIFY filterDormUuidChanged)

public:
    explicit StudentsViewModel(StudentRepository& studentRepo, AllocationService& allocationService, QObject* parent = nullptr);

    QVariantList students() const;
    QVariantList availableRooms() const;
    QString errorMessage() const;
    QString searchQuery() const;
    void setSearchQuery(const QString& query);
    QString filterDormUuid() const;
    void setFilterDormUuid(const QString& uuid);

    Q_INVOKABLE void loadStudents();
    Q_INVOKABLE void addStudent(const QString& fullName, const QString& gender, const QString& department, int year, const QString& phone, const QString& origin, const QString& admissionType);
    Q_INVOKABLE void updateStudent(const QString& uuid, const QString& fullName, const QString& gender, const QString& department, int year, const QString& phone, const QString& origin, const QString& admissionType);
    Q_INVOKABLE void deleteStudent(const QString& uuid);
    Q_INVOKABLE void assignRoom(const QString& studentUuid, const QString& roomUuid);

    Q_INVOKABLE void deallocateStudent(const QString& studentUuid);
    Q_INVOKABLE void addViolation(const QString& studentUuid, const QString& type, const QString& description, double fine);
    Q_INVOKABLE void clearError();

signals:
    void studentsChanged();
    void availableRoomsChanged();
    void errorMessageChanged();
    void searchQueryChanged();
    void filterDormUuidChanged();
    void operationSuccess();

private:
    StudentRepository& m_studentRepo;
    AllocationService& m_allocationService;
    QString m_errorMessage;
    QString m_searchQuery;
    QString m_filterDormUuid;
};

#endif // STUDENTSVIEWMODEL_H
