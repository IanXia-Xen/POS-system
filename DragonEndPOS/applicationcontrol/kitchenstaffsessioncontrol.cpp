#include "applicationcontrol/kitchenstaffsessioncontrol.h"

#include "storage/useraccount.h"
#include "applicationcontrol/storagecontrol.h"
#include "applicationcontrol/completeordercontrol.h"

KitchenStaffSessionControl::KitchenStaffSessionControl(StorageControl& storage, UserId user, QObject* parent)
    : UserSessionControl(storage, user, parent)
{}

const KitchenStaffAccount& KitchenStaffSessionControl::getKitchenStaffUser() const {
    return dynamic_cast<const KitchenStaffAccount&>(storage.getUserById(user));
}

QVector<const Order*> KitchenStaffSessionControl::getOrderQueue() const {
    QVector<const Order*> orders;
    for (OrderId order : storage.getOrderQueue().inspect()) {
        orders.append(&storage.getOrderById(order));
    }
    return orders;
}

QMap<const MenuItem*, quint16> KitchenStaffSessionControl::getMenuItemsForOrder(OrderId order) const {
    QMap<const MenuItem*, quint16> items;
    const Order& orderObj = storage.getOrderById(order);
    for (MenuItemId item : orderObj.getItems().keys()) {
        items.insert(storage.getMenu()[item], orderObj.getItems()[item]);
    }
    return items;
}

CompleteOrderControl& KitchenStaffSessionControl::prepareCompleteOrderControl(OrderId order) {
    completeOrderControl.emplace(storage, order);
    return completeOrderControl.value();
}

void KitchenStaffSessionControl::completeOrder() {
    completeOrderControl.value().completeOrder();
    completeOrderControl.reset();
}
