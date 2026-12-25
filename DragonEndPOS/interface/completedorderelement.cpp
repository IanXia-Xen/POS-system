#include "completedorderelement.h"

#include <QLabel>
#include <QHBoxLayout>

CompletedOrderElement::CompletedOrderElement(const Order& order, QWidget* parent)
    : QFrame(parent)
    , orderId(order.getId())
{
    setObjectName("orderQueueElement");
    setFixedHeight(80);

    QHBoxLayout* layout = new QHBoxLayout(this);

    QLabel* orderIdLabel = new QLabel(QString("#%1").arg(order.getId()), this);
    QLabel* dateLabel = new QLabel(QString("Ordered %1").arg(order.getDatePurchased().toString()), this);

    pickUpButton = new QPushButton("Mark as Picked Up", this);
    pickUpButton->setObjectName("pickUpButton");

    layout->addWidget(orderIdLabel);
    layout->addStretch();
    layout->addWidget(dateLabel);
    layout->addStretch();
    layout->addWidget(pickUpButton);

    connect(pickUpButton, &QPushButton::pressed, this, [this]() {
        emit pickUpRequested(this->orderId);
    });
}
