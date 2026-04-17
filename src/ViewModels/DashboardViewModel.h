#ifndef DASHBOARDVIEWMODEL_H
#define DASHBOARDVIEWMODEL_H

#include <QObject>
#include "../Repositories/StudentRepository.h"
#include "../Repositories/RoomRepository.h"

class DashboardViewModel : public QObject {
    Q_OBJECT
    Q_PROPERTY(int totalStudents READ totalStudents NOTIFY statsChanged)
    Q_PROPERTY(int totalRooms READ totalRooms NOTIFY statsChanged)
    Q_PROPERTY(int totalCapacity READ totalCapacity NOTIFY statsChanged)
    Q_PROPERTY(bool enableViolations READ enableViolations WRITE setEnableViolations NOTIFY enableViolationsChanged)

public:
    explicit DashboardViewModel(StudentRepository& studentRepo, RoomRepository& roomRepo, QObject* parent = nullptr);

    int totalStudents() const;
    int totalRooms() const;
    int totalCapacity() const;
    bool enableViolations() const;
    void setEnableViolations(bool enable);

    Q_INVOKABLE void refreshStats();

signals:
    void statsChanged();
    void enableViolationsChanged();

private:
    StudentRepository& m_studentRepo;
    RoomRepository& m_roomRepo;
    bool m_enableViolations = false;
};

#endif // DASHBOARDVIEWMODEL_H
