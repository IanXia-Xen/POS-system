#ifndef STORAGEMANAGER_H
#define STORAGEMANAGER_H

#include <optional>

#include <QString>
#include <QVector>

#include <QCoreApplication>
#include <QDebug>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>

#include "storage/order.h"
#include "typedefs.h"
#include "storage/menuitem.h"
#include "storage/orderqueue.h"
#include "storage/useraccount.h"
#include "storage/manageraccount.h"
#include "storage/cashieraccount.h"
#include "storage/customeraccount.h"
#include "storage/kitchenstaffaccount.h"
#include "storage/administratoraccount.h"

class StorageManager {
public:
    // Constructor should aquire database connection, destructor should release database connection
    StorageManager();
    ~StorageManager();

    StorageManager(const StorageManager&) = delete;
    StorageManager& operator=(const StorageManager&) = delete;

    const OrderQueue& getOrderQueue() const;
    OrderQueue& getOrderQueueMut();

    const QMap<UserId, UserAccount*>& getUsers() const;
    QMap<UserId, UserAccount*>& getUsersMut();

    const QMap<OrderId, Order*>& getOrders() const;
    QMap<OrderId, Order*>& getOrdersMut();

    const QMap<MenuItemId, MenuItem*>& getMenu() const;
    QMap<MenuItemId, MenuItem*>& getMenuMut();

    OrderId getNextAvailableOrderId();

    void saveUsers();
    void saveOrders();
    void saveMenuItems();
    void saveIncompleteOrders();

    OrderQueue loadIncompleteOrders();
    QMap<UserId, UserAccount*> loadUsers();
    QMap<OrderId, Order*> loadOrders();
    QMap<MenuItemId, MenuItem*> loadMenuItems();
    // to be implemented later, for writing back to db
    void writeModifications();
    // can be broken out into multiple functions if the abstraction is nicer
private:
    OrderQueue incompleteOrders;
    // These all need to be pointers for frustrating c++ reasons
    QMap<UserId, UserAccount*> usersById;
    QMap<OrderId, Order*> ordersById;
    QMap<MenuItemId, MenuItem*> menuItemsById;

    OrderId nextAvailableOrderId = 0;
    QSqlDatabase db;
};

#endif
