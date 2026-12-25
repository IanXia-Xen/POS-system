#ifndef STORAGECONTROL_H
#define STORAGECONTROL_H

#include "storage/orderqueue.h"
#include "storage/useraccount.h"
#include "storage/storagemanager.h"

class StorageControl {
public:
    StorageControl();
    ~StorageControl();
    StorageControl(const StorageControl&) = delete;
    StorageControl& operator=(const StorageControl&) = delete;

    const UserAccount& getUserById(UserId id) const;
    // Can be used for authentication
    std::optional<UserId> getUserIdByNameOrUsername(QString nameOrUsername) const;
    const Order& getOrderById(OrderId id) const;
    const OrderQueue& getOrderQueue() const;
    const QMap<MenuItemId, MenuItem*>& getMenu() const;
    QVector<const Order*> getCompletedOrders();

    // Use with care
    // ALL data validation must be performed by control objects. These functions do not check that
    // parameters are correct (e.g. doesn't check if a customer has sufficiant loyalty points or account credit,
    // does not check that userid refers to a customer, etc.)
    // When DB is hooked up, these are the functions that need to write back to the DB when they're called
    OrderId submitOrder(UserId customer, const QMap<MenuItemId, quint16>& items, const Order::Numbers& numbers);
    void completeOrder(OrderId order);
    void cancelOrder(OrderId order);
    void pickUpOrder(OrderId order);
    void updateUserEmail(UserId id, QString newEmail);
    void updateUserAddress(UserId id, QString newAddress);
    void setMenuItemPrice(MenuItemId id, Money::Cents newPrice);

private:
    StorageManager storage;
};

#endif // STORAGECONTROL_H
