#include "customerdash.h"

#include <QHeaderView>
#include <QMessageBox>
#include <QScrollArea>
#include <QStringList>
#include <algorithm>

CustomerDash::CustomerDash(QWidget* parent)
    : QWidget(parent)
{
    setObjectName("customerDash");

    setupUI();
    setupConnections();
    reset();

    //idk turns out the global in styles main.qss takes over so i have to manually set this shit
    setStyleSheet(R"(
        QLabel {
            color: #102e37;
        }

        QLabel#titleLabel {
            color: white;
        }

        QLabel#balanceValue {
            font-size: 25px;
            font-weight: bold;
        }

        QFrame#currentOrderFrame,
        QFrame#historyFrame {
            background-color: white;
            border: 1px solid #d8d9da;
            border-radius: 12px;
        }

        QTableWidget {
            background-color: white;
            color: #102e37;
        }

        QHeaderView::section {
            background-color: #15323a;
            color: white;
            font-weight: bold;
            padding: 8px;
        }
    )");
}

//main page layout
void CustomerDash::setupUI()
{
    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(20, 20, 20, 20);
    layout->setSpacing(15);
    layout->addWidget(createHeader());

    //scrollable area for the orders etc 
    QScrollArea* scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);

    QWidget* content = new QWidget();
    QVBoxLayout* contentLayout = new QVBoxLayout(content);
    contentLayout->addLayout(createBalances());
    contentLayout->addWidget(createCurrentOrder());
    contentLayout->addWidget(createOrderHistory(), 1);

    scroll->setWidget(content);
    layout->addWidget(scroll, 1);
    layout->addLayout(createNavigation());
}

//header 
QFrame* CustomerDash::createHeader()
{
    QFrame* frame = new QFrame(this);
    frame->setObjectName("header");

    QHBoxLayout* layout = new QHBoxLayout(frame);

    QLabel* title = new QLabel("Order History");
    title->setObjectName("titleLabel");

    logoutButton = new QPushButton("Log Out");
    logoutButton->setObjectName("logoutButton");
    layout->addWidget(title);
    layout->addStretch();
    layout->addWidget(logoutButton);

    return frame;
}

//balance card for loyalty and credit
QFrame* CustomerDash::createBalanceCard(
    const QString& title,
    QLabel*& valueLabel,
    const QString& defaultValue)
{
    QFrame* card = new QFrame(this);
    card->setObjectName("balanceCard");

    QVBoxLayout* layout = new QVBoxLayout(card);

    QLabel* titleLabel = new QLabel(title);
    titleLabel->setObjectName("accountFieldLabel");

    valueLabel = new QLabel(defaultValue);
    valueLabel->setObjectName("balanceValue");
    layout->addWidget(titleLabel);
    layout->addWidget(valueLabel);

    return card;
}

//balances
QHBoxLayout* CustomerDash::createBalances()
{
    QHBoxLayout* layout = new QHBoxLayout();

    layout->addWidget(createBalanceCard(
        "Loyalty Balance", loyaltyLabel, "0"), 1);

    layout->addWidget(createBalanceCard(
        "Credit Balance", creditLabel, "$0.00"), 1);

    return layout;
}

//current order portion
QFrame* CustomerDash::createCurrentOrder()
{
    QFrame* frame = new QFrame(this);
    frame->setObjectName("currentOrderFrame");

    QVBoxLayout* layout = new QVBoxLayout(frame);
    currentOrderLabel = new QLabel("Current Order");
    currentOrderLabel->setObjectName("sectionTitle");

    currentDetailsLabel = new QLabel();
    currentDetailsLabel->setWordWrap(true);
    currentDetailsLabel->setTextFormat(Qt::PlainText);

    cancelButton = new QPushButton("Cancel Order");
    cancelButton->setObjectName("cancelOrderButton");

    layout->addWidget(currentOrderLabel);
    layout->addWidget(currentDetailsLabel);
    layout->addWidget(cancelButton, 0, Qt::AlignRight);

    return frame;
}

//order history portion
QFrame* CustomerDash::createOrderHistory()
{
    QFrame* frame = new QFrame(this);
    frame->setObjectName("historyFrame");

    QVBoxLayout* layout = new QVBoxLayout(frame);

    QLabel* title = new QLabel("Last 5 Orders");
    title->setObjectName("sectionTitle");

    historyTable = new QTableWidget(0, 5);
    historyTable->setHorizontalHeaderLabels({
        "Order Number",
        "Date",
        "Amount Charged",
        "Status",
        "Details"
    });

    historyTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    historyTable->verticalHeader()->hide();
    historyTable->verticalHeader()->setDefaultSectionSize(45);
    historyTable->setMinimumHeight(280);
    historyTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    historyTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    historyTable->setSelectionMode(QAbstractItemView::SingleSelection);

    layout->addWidget(title);
    layout->addWidget(historyTable);

    return frame;
}

//nav buttons 
QHBoxLayout* CustomerDash::createNavigation()
{
    QHBoxLayout* layout = new QHBoxLayout();
    backButton = new QPushButton("Back to Menu");
    accountButton = new QPushButton("My Account");

    layout->addWidget(backButton, 1);
    layout->addWidget(accountButton, 1);

    return layout;
}

//HOLY PRAISE THE LORD FOR VSCODE AUTO COMPLETE 
void CustomerDash::setupConnections()
{
    connect(
        backButton, 
        &QPushButton::clicked,
        this, &CustomerDash::backRequested
    );

    connect(
        logoutButton, 
        &QPushButton::clicked,
        this, &CustomerDash::logoutRequested
    );

    connect(
        accountButton, 
        &QPushButton::clicked,
        this, &CustomerDash::accountRequested
    );

    connect(
        cancelButton, 
        &QPushButton::clicked,
        this, &CustomerDash::confirmCancellation
    );
}

//load customer info 
void CustomerDash::loadDashboard(
    const CustomerSessionControl& session)
{
    setBalances(session.getCustomer());
    displayCurrentOrder(session.getCurrentOrder(), session);
    displayOrderHistory(session);
}


//update info for balances when changes made 
void CustomerDash::setBalances(
    const CustomerAccount& customer)
{
    loyaltyLabel->setText(QString::number(customer.getLoyaltyPoints()));
    creditLabel->setText(Money::centsToString(customer.getAccountCredit()));
}

//need to change menu ids and stuff to readable names 
QString CustomerDash::formatOrderItems(
    const Order& order,
    const CustomerSessionControl& session) const
{
    QStringList items;
    const auto& menu = session.getMenu();
    const auto& orderItems = order.getItems();

    for (auto it = orderItems.cbegin(); it != orderItems.cend(); ++it)
    {
        const MenuItem* item = menu.value(it.key(), nullptr);
        
        //tenary cause i think im COOL 
        QString name = item
            ? item->getName()
            : QString("Item #%1").arg(it.key());

        items.append(QString("%1 x %2").arg(it.value()).arg(name));
    }

    return items.join("\n");
}

//idk if this is best way to do it but feel free to change format when you review 
QString CustomerDash::formatOrderDetails(
    const Order& order,
    const CustomerSessionControl& session) const
{
    const auto& n = order.getNumbers();
    QStringList details = {
        QString("Order #%1").arg(order.getId()),
        "Date: " + order.getDatePurchased().toString("yyyy-MM-dd"),
        "Status: " + toString(order.getStatus()),

        "\nItems Purchased:",
        formatOrderItems(order, session),

        "\nSubtotal: " + Money::centsToString(n.price),
        "Tax: " + Money::centsToString(n.tax),
        "Total: " + Money::centsToString(n.finalPrice),

        "Loyalty Points Used: " + QString::number(n.loyaltyPointsUsed),
        "Loyalty Points Earned: " + QString::number(n.loyaltyPointsEarned),

        "Account Credit Used: " + Money::centsToString(n.accountCreditUsed),
        "Amount Charged: " + Money::centsToString(n.amountCharged)
    };

    return details.join("\n");
}

//display curr order 
void CustomerDash::displayCurrentOrder(
    const Order* order,
    const CustomerSessionControl& session)
{
    if (!order ||
        (order->getStatus() != OrderStatus::InProgress &&
         order->getStatus() != OrderStatus::Completed))
    {
        clearCurrentOrder();
        return;
    }

    currentDetailsLabel->setText(formatOrderDetails(*order, session));
    cancelButton->setEnabled(true);
}

void CustomerDash::clearCurrentOrder()
{
    currentDetailsLabel->setText("No current order");

    cancelButton->setEnabled(false);
}

//previous orders --> need to make it last 5 i think the specs said so should be historical 
void CustomerDash::addHistoryRow(
    const Order& order,
    const CustomerSessionControl& session)
{
    int row = historyTable->rowCount();
    historyTable->insertRow(row);

    QStringList values = {
        QString::number(order.getId()),
        order.getDatePurchased().toString("yyyy-MM-dd"),
        Money::centsToString(order.getNumbers().amountCharged),
        toString(order.getStatus())
    };

    //use loop to add values 
    for (int column = 0; column < values.size(); column++)
    {
        historyTable->setItem(
            row, column, new QTableWidgetItem(values[column]));
    }

    historyDetails.append(formatOrderDetails(order, session));

    QPushButton* button = new QPushButton("View Details");
    historyTable->setCellWidget(row, 4, button);

    connect(
        button,
        &QPushButton::clicked, 
        this,[this, row]() { showOrderDetails(row); }
    );
}

//display five most recent
void CustomerDash::displayOrderHistory(
    const CustomerSessionControl& session)
{
    historyTable->setRowCount(0);
    historyDetails.clear();
    QVector<const Order*> orders = session.getOrderHistory();

    for (const Order* order : orders)
    {
        if (historyTable->rowCount() >= 5) {
            break;
        }

        // No need to check, if it's in the order history this is true by definition
//        if (order->getStatus() == OrderStatus::PickedUp ||
//            order->getStatus() == OrderStatus::Cancelled)
//        {
        addHistoryRow(*order, session);
//        }
    }
}

//details for historiacl
void CustomerDash::showOrderDetails(int row)
{
    if (row < 0 || row >= historyDetails.size())
        return;

    QMessageBox dialog(this);

    dialog.setWindowTitle("Order Details");
    dialog.setTextFormat(Qt::PlainText);
    dialog.setText(historyDetails[row]);
    dialog.setStandardButtons(QMessageBox::Ok);
    dialog.exec();
}

//confirm cancel
void CustomerDash::confirmCancellation()
{
    auto response = QMessageBox::question(
        this,
        "Cancel Order",
        "Are you REALLY sure you wanna cancel? O________________O",
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No);

    if (response == QMessageBox::Yes)
        emit cancelOrderRequested();
}

//clear info on logout 
void CustomerDash::reset()
{
    loyaltyLabel->setText("0");
    creditLabel->setText("$0.00");
    clearCurrentOrder();
    historyTable->setRowCount(0);
    historyDetails.clear();
}
