#include "kitchenstaffpage.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QScrollArea>
#include <QTextBrowser>

#include "interface/orderqueueelement.h"
#include "interface/userheader.h"
#include "interface/mainwindow.h"

KitchenStaffPage::KitchenStaffPage(QWidget *parent)
    : QWidget(parent)
    , mainWindow(*dynamic_cast<MainWindow*>(parent))
{
    setupUi();
    refreshOrderQueue();
}

void KitchenStaffPage::setupUi() {
    //mosmtly copy pasted from other implementions
    setObjectName("kitchenStaffPage");
    setAttribute(Qt::WA_StyledBackground, true);

    QVBoxLayout* rootLayout = new QVBoxLayout(this);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);

    QWidget* rootWidget = new QWidget(this);
    rootLayout->addWidget(rootWidget);

    QVBoxLayout* mainLayout = new QVBoxLayout(rootWidget);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(15);

    header = new UserHeader(session().getKitchenStaffUser(), rootWidget);
    mainLayout->addWidget(header);
    connect(
        header,
        &UserHeader::logout,
        this,
        &KitchenStaffPage::logoutRequested
    );

    kitchenStaffPages = new QStackedWidget(this);
    mainLayout->addWidget(kitchenStaffPages);

    orderQueuePage = new QWidget(kitchenStaffPages);
    orderQueuePage->setObjectName("orderQueuePage");

    QVBoxLayout* orderQueueAreaLayout = new QVBoxLayout(orderQueuePage);
    orderQueueLabel = new QLabel("Order Queue", orderQueuePage);
    orderQueueLabel->setObjectName("orderQueueTitle");
    orderQueueAreaLayout->addWidget(orderQueueLabel);

    QScrollArea* scrollArea = new QScrollArea(orderQueuePage);
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);

    orderQueueContainer = new QWidget(orderQueuePage);
    orderQueueContainer->setObjectName("orderQueueContainer");
    orderQueueLayout = new QVBoxLayout(orderQueueContainer);
    orderQueueLayout->setSpacing(15);
    orderQueueLayout->setAlignment(Qt::AlignTop);

    scrollArea->setWidget(orderQueueContainer);

    orderQueueAreaLayout->addWidget(scrollArea);

    orderDetailsPage = new QWidget(kitchenStaffPages);
    orderDetailsLayout = new QVBoxLayout(orderDetailsPage);

    kitchenStaffPages->addWidget(orderQueuePage);
    kitchenStaffPages->addWidget(orderDetailsPage);
    kitchenStaffPages->setCurrentWidget(orderQueuePage);
}

void KitchenStaffPage::refreshOrderQueue() {
    MainWindow::clearLayout(orderQueueLayout);
    orderQueueLabel->setText(session().getOrderQueue().isEmpty() ? "Nothing in Order Queue" : "Order Queue");

    for (const Order* order : session().getOrderQueue()) {
        OrderQueueElement* element = new OrderQueueElement(*order, orderQueueContainer);
        orderQueueLayout->addWidget(element);
        connect(element, &OrderQueueElement::viewRequested, this, [this](OrderId order) {
            this->viewOrder(order);
        });
        connect(element, &OrderQueueElement::completeRequested, this, [this](OrderId order) {
            this->handleCompleteOrder(order);
        });
    }
}

void KitchenStaffPage::handleCompleteOrder(OrderId order) {
    CompleteOrderControl& completeOrderControl = session().prepareCompleteOrderControl(order);
    connect(&completeOrderControl, &CompleteOrderControl::success, this, [this](OrderId _) {
        Q_UNUSED(_);
        if (this->kitchenStaffPages->currentWidget() == this->orderDetailsPage) {
            this->kitchenStaffPages->setCurrentWidget(this->orderQueuePage);
        }
        this->refreshOrderQueue();
    });
    session().completeOrder();
}

void KitchenStaffPage::viewOrder(OrderId order) {
    for (const Order* orderObj : session().getOrderQueue()) {
        if (orderObj->getId() == order) {
            kitchenStaffPages->setCurrentWidget(orderDetailsPage);
            refreshOrderDetailsPage(*orderObj);
        }
    }
}

void addNamedText(QWidget* owner, QLayout* layout, QString text, QString textName) {
    QLabel* textLabel = new QLabel(text, owner);
    textLabel->setObjectName(textName);
    layout->addWidget(textLabel);
}

void KitchenStaffPage::refreshOrderDetailsPage(const Order &order) {
    MainWindow::clearLayout(orderDetailsLayout);

    QWidget* orderDetailsHeaderContainer = new QWidget(orderDetailsPage);
    QHBoxLayout* orderDetailsHeaderLayout = new QHBoxLayout(orderDetailsHeaderContainer);
    QLabel* orderDetailsHeader = new QLabel(QString("Details for order #%1").arg(order.getId()), orderDetailsPage);
    orderDetailsHeader->setObjectName("sectionTitle");
    orderDetailsHeaderLayout->addWidget(orderDetailsHeader);
    orderDetailsHeaderLayout->addStretch();
    orderDetailsBackButton = new QPushButton("Go Back", orderDetailsHeaderContainer);
    connect(orderDetailsBackButton, &QPushButton::clicked, this, [this]() {
        this->kitchenStaffPages->setCurrentWidget(this->orderQueuePage);
    });
    orderDetailsCompleteButton = new QPushButton("Complete Order", orderDetailsHeaderContainer);
    connect(orderDetailsCompleteButton, &QPushButton::clicked, this, [this, &order]() {
        this->handleCompleteOrder(order.getId());
    });
    orderDetailsHeaderLayout->addWidget(orderDetailsBackButton);
    orderDetailsHeaderLayout->addWidget(orderDetailsCompleteButton);
    orderDetailsLayout->addWidget(orderDetailsHeaderContainer);

    QScrollArea* orderDetailsScrollArea = new QScrollArea(orderDetailsPage);
    orderDetailsScrollArea->setWidgetResizable(true);
    orderDetailsScrollArea->setFrameShape(QFrame::NoFrame);

    QWidget* orderDetailsContainer = new QWidget(orderDetailsPage);
    orderDetailsContainer->setObjectName("orderDetailsContainer");
    QVBoxLayout* orderDetailsTextLayout = new QVBoxLayout(orderDetailsContainer);
    orderDetailsTextLayout->setSpacing(15);
    orderDetailsTextLayout->setAlignment(Qt::AlignTop);

    addNamedText(orderDetailsContainer, orderDetailsTextLayout,
                 QString("Ordered on %1").arg(order.getDatePurchased().toString()), "date");
    addNamedText(orderDetailsContainer, orderDetailsTextLayout,
                 QString("Menu Items:"), "whatever");

    QMap<const MenuItem*, quint16> menuItems = session().getMenuItemsForOrder(order.getId());
    for (const MenuItem* item : menuItems.keys()) {
        addNamedText(orderDetailsContainer, orderDetailsTextLayout,
                     QString("    %1 x%2:").arg(item->getName()).arg(menuItems[item]), "whatever");
        for (const IngredientType ingredient : item->getIngredients().keys()) {
            addNamedText(orderDetailsContainer, orderDetailsTextLayout,
                         QString("        %1 x%2").arg(toString(ingredient)).arg(menuItems[item] * item->getIngredients()[ingredient]), "whatever");
        }
    }

    orderDetailsScrollArea->setWidget(orderDetailsContainer);
    orderDetailsLayout->addWidget(orderDetailsScrollArea);
}

KitchenStaffSessionControl& KitchenStaffPage::session() {
    return *dynamic_cast<KitchenStaffSessionControl*>(mainWindow.getSession().value());
}
