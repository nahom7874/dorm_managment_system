#ifndef ROOMSVIEWMODEL_H
#define ROOMSVIEWMODEL_H

#include <QObject>
#include <QVariantList>
#include "../Repositories/RoomRepository.h"
#include "../Repositories/DormRepository.h"
#include "../Services/UuidService.h"

class RoomsViewModel : public QObject {
    Q_OBJECT
    Q_PROPERTY(QVariantList rooms READ rooms NOTIFY roomsChanged)
    Q_PROPERTY(QVariantList dorms READ dorms NOTIFY dormsChanged)
    Q_PROPERTY(QString errorMessage READ errorMessage NOTIFY errorMessageChanged)
    Q_PROPERTY(QString searchQuery READ searchQuery WRITE setSearchQuery NOTIFY searchQueryChanged)
    Q_PROPERTY(QString filterDormUuid READ filterDormUuid WRITE setFilterDormUuid NOTIFY filterDormUuidChanged)
    Q_PROPERTY(int filterFloor READ filterFloor WRITE setFilterFloor NOTIFY filterFloorChanged)
    Q_PROPERTY(QString filterAvailability READ filterAvailability WRITE setFilterAvailability NOTIFY filterAvailabilityChanged)

public:
    explicit RoomsViewModel(RoomRepository& roomRepo, DormRepository& dormRepo, QObject* parent = nullptr);

    QVariantList rooms() const;
    QVariantList dorms() const;
    QString errorMessage() const;
    
    QString searchQuery() const;
    void setSearchQuery(const QString& query);
    QString filterDormUuid() const;
    void setFilterDormUuid(const QString& uuid);
    int filterFloor() const;
    void setFilterFloor(int floor);
    QString filterAvailability() const;
    void setFilterAvailability(const QString& availability);

    Q_INVOKABLE void loadData();
    Q_INVOKABLE void addRoom(const QString& dormUuid, const QString& roomNumber, int floor, int numberOfBeds);
    Q_INVOKABLE void addRoomRange(const QString& dormUuid, int floor, int numberOfBeds, int startNumber, int endNumber);
    Q_INVOKABLE void updateRoom(const QString& uuid, const QString& dormUuid, const QString& roomNumber, int floor, int numberOfBeds);
    Q_INVOKABLE void deleteRoom(const QString& uuid);
    Q_INVOKABLE void clearError();

signals:
    void roomsChanged();
    void dormsChanged();
    void errorMessageChanged();
    void searchQueryChanged();
    void filterDormUuidChanged();
    void filterFloorChanged();
    void filterAvailabilityChanged();
    void operationSuccess();

private:
    RoomRepository& m_roomRepo;
    DormRepository& m_dormRepo;
    QString m_errorMessage;
    QString m_searchQuery;
    QString m_filterDormUuid;
    int m_filterFloor = -1;
    QString m_filterAvailability = "all";
};

#endif // ROOMSVIEWMODEL_H
