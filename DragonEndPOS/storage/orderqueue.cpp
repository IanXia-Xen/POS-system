#include "storage/orderqueue.h"

#include "typedefs.h"

OrderQueue::OrderQueue() {}

void OrderQueue::pushOrder(OrderId order) {
    queue.push_front(order);
}

bool OrderQueue::popOrder(OrderId id) {
    qint32 idx = 0;
    for (const OrderId orderId : queue) {
        if (orderId == id) {
            (void)queue.takeAt(idx);
            return true;
        }
        ++idx;
    }

    return false;
}

const QVector<OrderId>& OrderQueue::inspect() const {
    return queue;
}
