#include "applicationcontrol/cashiersessioncontrol.h"

CashierSessionControl::CashierSessionControl(StorageControl& storage, UserId cashier, QObject *parent)
    : UserSessionControl(storage, cashier, parent)
{}

const CashierAccount& CashierSessionControl::getCashier() const {
    return dynamic_cast<const CashierAccount&>(storage.getUserById(user));
}

const QVector<const Order*> CashierSessionControl::getCompletedOrders() const {
    return storage.getCompletedOrders();
}

MarkOrderPickedUpControl& CashierSessionControl::prepareMarkOrderPickedUpControl(OrderId order) {
    markOrderPickedUpControl.emplace(storage, order);
    return markOrderPickedUpControl.value();
}

void CashierSessionControl::markOrderPickedUp() {
    markOrderPickedUpControl.value().markOrderPickedUp();
    markOrderPickedUpControl.reset();
}
