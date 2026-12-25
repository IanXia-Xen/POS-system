#include "applicationcontrol/customersessioncontrol.h"

#include "applicationcontrol/storagecontrol.h"

CustomerSessionControl::CustomerSessionControl(StorageControl& storage, UserId customer, QObject* parent)
    : UserSessionControl(storage, customer, parent)
{}

const CustomerAccount& CustomerSessionControl::getCustomer() const {
    return dynamic_cast<const CustomerAccount&>(storage.getUserById(user));
}

QVector<const Order*> CustomerSessionControl::getOrderHistory() const {
    QVector<const Order*> orderHistoryView;
    for (OrderId orderId : getCustomer().getOrderHistory()) {
        orderHistoryView.append(&storage.getOrderById(orderId));
    }
    std::sort(orderHistoryView.begin(), orderHistoryView.end(), [](const Order* a, const Order* b) {
        return a->getDatePurchased() < b->getDatePurchased();
    });
    std::reverse(orderHistoryView.begin(), orderHistoryView.end());
    return orderHistoryView;
}

PlaceOnlineOrderControl& CustomerSessionControl::preparePlaceOnlineOrderControl() {
    placeOnlineOrderControl.emplace(storage, user);
    return placeOnlineOrderControl.value();
}

void CustomerSessionControl::placeOnlineOrder() {
    placeOnlineOrderControl.value().submitOrder();
    placeOnlineOrderControl.reset();
}

void CustomerSessionControl::cancelPlaceOnlineOrder() {
    placeOnlineOrderControl.reset();
}

CancelOrderControl& CustomerSessionControl::prepareCancelOrderControl() {
    cancelOrderControl.emplace(storage, user);
    return cancelOrderControl.value();
}

void CustomerSessionControl::cancelOrder() {
    cancelOrderControl.value().cancelOrder();
    cancelOrderControl.reset();
}


ChangeDetailsControl& CustomerSessionControl::prepareChangeDetailsControl() {
    changeDetailsControl.emplace(storage, user);
    return changeDetailsControl.value();
}

void CustomerSessionControl::changeDetails(QString email, QString address) {
    changeDetailsControl.value().changeDetails(email, address);
    changeDetailsControl.reset();
}

//ian: added for customerdash to get order stuff as per the .h
const Order* CustomerSessionControl::getCurrentOrder() const {
    auto currentOrder = getCustomer().getCurrentOrder();

    if (!currentOrder.has_value())
    {
        return nullptr;
    }

    return &storage.getOrderById(currentOrder.value());
}

const QMap<MenuItemId, MenuItem*>&
CustomerSessionControl::getMenu() const
{
    return storage.getMenu();
}
