#include "orderqueueelement.h"

#include <QLabel>
#include <QHBoxLayout>

OrderQueueElement::OrderQueueElement(const Order& order, QWidget* parent)
    : QFrame(parent)
    , orderId(order.getId())
{
    setObjectName("orderQueueElement");
    setFixedHeight(80);

    QHBoxLayout* layout = new QHBoxLayout(this);

    QLabel* orderIdLabel = new QLabel(QString("#%1").arg(order.getId()), this);
    QLabel* dateLabel = new QLabel(QString("Ordered %1").arg(order.getDatePurchased().toString()), this);

    viewButton = new QPushButton("View", this);
    viewButton->setObjectName("orderQueueViewButton");
    completeButton = new QPushButton("Complete", this);
    completeButton->setObjectName("completeButton");

    layout->addWidget(orderIdLabel);
    layout->addStretch();
    layout->addWidget(dateLabel);
    layout->addStretch();
    layout->addWidget(viewButton);
    layout->addWidget(completeButton);

    connect(viewButton, &QPushButton::pressed, this, [this]() {
        emit viewRequested(orderId);
    });
    connect(completeButton, &QPushButton::pressed, this, [this]() {
        emit completeRequested(orderId);
    });
}
