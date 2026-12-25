#include "applicationcontrol/completeordercontrol.h"

#include <QDebug>

#include "storage/useraccount.h"
#include "applicationcontrol/storagecontrol.h"
#include "applicationcontrol/usersessioncontrol.h"

CompleteOrderControl::CompleteOrderControl(StorageControl& storage, OrderId order, QObject* parent)
    : QObject(parent)
    , order(order)
    , storage(storage)
{}

void CompleteOrderControl::completeOrder() {
    const Order& orderRef = storage.getOrderById(order);
    if (orderRef.getStatus() != OrderStatus::InProgress) {
        emit failure(FailureReason::OrderNotInProgress);
    }

    storage.completeOrder(order);
    emit success(order);
}
