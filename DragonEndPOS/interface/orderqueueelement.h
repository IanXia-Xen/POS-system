#ifndef ORDERQUEUEELEMENT_H
#define ORDERQUEUEELEMENT_H

#include <QFrame>
#include <QPushButton>

#include "storage/order.h"

class OrderQueueElement : public QFrame
{
    Q_OBJECT

public:
    OrderQueueElement(const Order& order, QWidget* parent = nullptr);

signals:
    void viewRequested(OrderId order);
    void completeRequested(OrderId order);

private:
    OrderId orderId;

    QPushButton* viewButton;
    QPushButton* completeButton;
};

#endif // ORDERQUEUEELEMENT_H
