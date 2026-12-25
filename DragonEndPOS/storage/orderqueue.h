#ifndef ORDERQUEUE_H
#define ORDERQUEUE_H

#include <optional>

#include <QVector>

#include "storage/order.h"

class OrderQueue {
public:
    explicit OrderQueue();
    void pushOrder(OrderId order);
    bool popOrder(OrderId id);
    const QVector<OrderId>& inspect() const;

private:
    QVector<OrderId> queue;
};

#endif // ORDERQUEUE_H
