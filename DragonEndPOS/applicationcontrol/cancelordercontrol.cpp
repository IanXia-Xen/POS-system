#include "applicationcontrol/cancelordercontrol.h"

CancelOrderControl::CancelOrderControl(StorageControl& storage, UserId customer, QObject *parent)
    : QObject(parent)
    , customer(customer)
    , storage(storage)
{}

void CancelOrderControl::cancelOrder() {
    const CustomerAccount& customerObject = dynamic_cast<const CustomerAccount&>(storage.getUserById(customer));
    const std::optional<OrderId> currentOrderOptional = customerObject.getCurrentOrder();
    if (!currentOrderOptional.has_value()) {
        emit failure(FailureReason::NoCurrentOrder);
        return;
    }
    const OrderId currentOrder = currentOrderOptional.value();
    // No need to check status, invariant says that customer.currentOrder is ALWAYS in progress or completed
    storage.cancelOrder(currentOrder);
    emit success();
}
