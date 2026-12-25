#ifndef PLACEONLINEORDERCONTROL_H
#define PLACEONLINEORDERCONTROL_H

#include <QObject>
#include <QVector>

#include "storage/order.h"
#include "storage/menuitem.h"
#include "storage/orderqueue.h"
#include "applicationcontrol/storagecontrol.h"

class PlaceOnlineOrderControl : public QObject {
    Q_OBJECT

public:
    struct TemporaryOrderItem {
        const MenuItem& item;
        quint16 amount;
    };

    struct TemporaryOrderView {
        QVector<TemporaryOrderItem> items;
    };

    enum class FailureReason {
        NotEnoughLoyaltyPoints,
        TooManyLoyaltyPoints,
        NotEnoughAccountCredit,
        NegativeAmountCharged,
    };

    explicit PlaceOnlineOrderControl(StorageControl& storage, UserId customer, QObject* parent = nullptr);
    TemporaryOrderView getCurrentOrder();

    void addItemToOrder(MenuItemId item);
    void removeItemFromOrder(MenuItemId item);

    void setLoyaltyPointsForOrder(Money::Dollars loyaltyPoints);
    void setAccountCreditForOrder(Money::Cents accountCredit);

    void submitOrder();

signals:
    void success(OrderId order);
    void failure(FailureReason reason);

private:
    StorageControl& storage;
    const UserId customer;
    QMap<MenuItemId, quint16> items;

    //ian: added {} same thing
    Order::Numbers numbers {};

    void recalculateOrderNumbers();
};

#endif // PLACEONLINEORDERCONTROL_H
