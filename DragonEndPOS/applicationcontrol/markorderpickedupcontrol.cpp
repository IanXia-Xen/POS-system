#include "applicationcontrol/markorderpickedupcontrol.h"

MarkOrderPickedUpControl::MarkOrderPickedUpControl(StorageControl& storage, OrderId order, QObject *parent)
    : QObject(parent)
    , storage(storage)
    , order(order)
{}

void  MarkOrderPickedUpControl::markOrderPickedUp() {
    storage.pickUpOrder(order);
    emit success();
}
