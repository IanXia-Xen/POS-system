#include "cashierpage.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QScrollArea>
#include <QTextBrowser>

#include "interface/completedorderelement.h"
#include "interface/userheader.h"
#include "interface/mainwindow.h"

CashierPage::CashierPage(QWidget *parent)
    : QWidget(parent)
    , mainWindow(*dynamic_cast<MainWindow*>(parent))
{
    setupUi();
    refreshOrders();
}

void CashierPage::setupUi() {
    setObjectName("cashierPage");
    setAttribute(Qt::WA_StyledBackground, true);

    QVBoxLayout* rootLayout = new QVBoxLayout(this);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);

    QWidget* rootWidget = new QWidget(this);
    rootLayout->addWidget(rootWidget);

    QVBoxLayout* mainLayout = new QVBoxLayout(rootWidget);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(15);

    header = new UserHeader(session().getCashier(), rootWidget);
    mainLayout->addWidget(header);
    connect(
        header,
        &UserHeader::logout,
        this,
        &CashierPage::logoutRequested
    );

    ordersPage = new QWidget(rootWidget);
    ordersPage->setObjectName("orderQueuePage");

    QVBoxLayout* orderQueueAreaLayout = new QVBoxLayout(ordersPage);
    orderQueueLabel = new QLabel("Orders Ready for Pickup", ordersPage);
    orderQueueLabel->setObjectName("orderQueueTitle");
    orderQueueAreaLayout->addWidget(orderQueueLabel);

    QScrollArea* scrollArea = new QScrollArea(ordersPage);
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);

    ordersContainer = new QWidget(ordersPage);
    ordersContainer->setObjectName("orderQueueContainer");
    ordersLayout = new QVBoxLayout(ordersContainer);
    ordersLayout->setSpacing(15);
    ordersLayout->setAlignment(Qt::AlignTop);

    scrollArea->setWidget(ordersContainer);

    orderQueueAreaLayout->addWidget(scrollArea);
    mainLayout->addWidget(ordersPage);
}

void CashierPage::refreshOrders() {
    MainWindow::clearLayout(ordersLayout);
    orderQueueLabel->setText(session().getCompletedOrders().isEmpty() ? "No orders ready for pickup" : "Orders Ready for Pickup");

    for (const Order* order : session().getCompletedOrders()) {
        CompletedOrderElement* element = new CompletedOrderElement(*order, ordersContainer);
        ordersLayout->addWidget(element);
        connect(element, &CompletedOrderElement::pickUpRequested, this, [this](OrderId id) {
            this->handlePickUpOrder(id);
        });
    }
}

CashierSessionControl& CashierPage::session() {
    return *dynamic_cast<CashierSessionControl*>(mainWindow.getSession().value());
}

void CashierPage::handlePickUpOrder(OrderId order) {
    MarkOrderPickedUpControl& markPickedUpControl = session().prepareMarkOrderPickedUpControl(order);
    connect(&markPickedUpControl, &MarkOrderPickedUpControl::success, this, [this]() {
        this->refreshOrders();
    });
    session().markOrderPickedUp();
}
