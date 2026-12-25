#ifndef COMPLETEDORDERELEMENT_H
#define COMPLETEDORDERELEMENT_H

#include <QFrame>
#include <QPushButton>

#include "storage/order.h"

class CompletedOrderElement : public QFrame
{
    Q_OBJECT

public:
    CompletedOrderElement(const Order& order, QWidget* parent = nullptr);

signals:
    void pickUpRequested(OrderId order);

private:
    OrderId orderId;

    QPushButton* pickUpButton;
};


#endif // COMPLETEDORDERELEMENT_H
