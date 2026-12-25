//by the grace of god turns out you cn create helper functions for this so you dont need a huge chunk of code like:
/**
 *  QWidget* contentArea = new QWidget(this);

    contentArea->setMaximumWidth(700);

    contentArea->setSizePolicy(
        QSizePolicy::Expanding,
        QSizePolicy::Expanding
    );

    QVBoxLayout* contentLayout =
        new QVBoxLayout(contentArea);

    contentLayout->setContentsMargins(0, 0, 0, 0);
    contentLayout->setSpacing(20);

    //cart items --> scrollable if too many 
    QScrollArea* scrollArea = new QScrollArea(contentArea);

    scrollArea->setObjectName("cartScroll");
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);
    
    scrollArea->setHorizontalScrollBarPolicy(
        Qt::ScrollBarAlwaysOff
    );
    scrollArea->setVerticalScrollBarPolicy(
        Qt::ScrollBarAlwaysOn
    );

    cartContainer = new QWidget();
    cartContainer->setObjectName("cartContainer");
    cartContainer->setAttribute(
        Qt::WA_StyledBackground, true
    );


(what i did for cartpage)
but instead you can make helper functions so its not as redundent copy and pasting that block then changing stuff
https://doc.qt.io/qt-6/layout.html
https://doc.qt.io/qt-6/qtwidgets-layouts-basiclayouts-example.html
*/
#include "interface/checkoutpage.h"

#include <QHBoxLayout>
#include <QScrollArea>
#include <QFrame>
#include <QSignalBlocker>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <limits>
#include <QMessageBox>

#include "interface/mainwindow.h"

static QLabel* createLabel(
    const QString& text,
    const QString& style = ""
)
{
    QLabel* label = new QLabel(text);
    label->setObjectName(style);
    return label;
}

static QVBoxLayout* createCard(
    QVBoxLayout* parent,
    const QString& title
)
{
    QFrame* card = new QFrame();
    card->setObjectName("cartSummary");

    QVBoxLayout* layout = new QVBoxLayout(card);
    layout->setContentsMargins(20, 20, 20, 20);
    layout->setSpacing(15);
    layout->addWidget(
        createLabel(
            title, "cartSummaryTitle"
        )
    );

    parent->addWidget(card);
    return layout;
}

static QLabel* addRow(
    QVBoxLayout* parent,
    const QString& text,
    const QString& value = "$0.00"
)
{
    QHBoxLayout* row = new QHBoxLayout();
    QLabel* valueLabel = new QLabel(value);
    row->addWidget(createLabel(text, "cartSummaryText"));
    row->addStretch();
    row->addWidget(valueLabel);
    parent->addLayout(row);

    return valueLabel;
}

static QString formatMoney(Money::Cents amount)
{
    return QString("$%1").arg(amount / 100.0, 0, 'f', 2);
}


static QLineEdit* createInput(
    const QString& placeholder,
    const QString& pattern,
    const QString& defaultValue
)
{
    QLineEdit* input = new QLineEdit();

    input->setMinimumHeight(45);
    input->setPlaceholderText(placeholder);
    input->setText(defaultValue);

    input->setValidator(
        new QRegularExpressionValidator(
            QRegularExpression(pattern), input
        )
    );

    return input;
}

// Constructor
CheckoutPage::CheckoutPage(QWidget* parent)
    : QWidget(parent)
    , mainWindow(*dynamic_cast<MainWindow*>(parent))
{
    setObjectName("checkoutPage");
    setAttribute(Qt::WA_StyledBackground, true);

    setupUI();
    setupConnections();
}

//interfaec
void CheckoutPage::setupUI()
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(25, 20, 25, 20);
    mainLayout->setSpacing(20);

    //header portion 
    QHBoxLayout* header = new QHBoxLayout();
    backButton = new QPushButton(QStringLiteral("\u2190"));
    backButton->setObjectName("cartBackButton");
    backButton->setFixedSize(45, 45);
    backButton->setToolTip("Back");

    logoutButton = new QPushButton("Log Out");
    logoutButton->setObjectName("cartLogoutButton");
    logoutButton->setFixedWidth(100);

    QLabel* title = createLabel("Checkout", "cartTitle");
    title->setAlignment(Qt::AlignCenter);

    header->addWidget(backButton);
    header->addSpacing(55);
    header->addWidget(title, 1);
    header->addWidget(logoutButton);

    mainLayout->addLayout(header);

    //scrollable --> if too man yitems
    QScrollArea* scroll = new QScrollArea();
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    QWidget* container = new QWidget();
    container->setObjectName("checkoutContainer");
    container->setAttribute(Qt::WA_StyledBackground, true);

    QHBoxLayout* centered = new QHBoxLayout(container);
    centered->setContentsMargins(0, 0, 0, 0);

    QWidget* content = new QWidget();
    content->setMaximumWidth(650);

    QVBoxLayout* layout = new QVBoxLayout(content);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(15);
    layout->setAlignment(Qt::AlignTop);

    //order details with paymentoptions --> granted its only loyalty/credit
    QVBoxLayout* details = createCard(layout, "Order Details");

    orderLayout = new QVBoxLayout();
    details->addLayout(orderLayout);

    QVBoxLayout* payment = createCard(layout, "Payment Options");
    loyaltyBalanceLabel = createLabel("", "cartSummaryText");
    loyaltyBalanceLabel->setWordWrap(true);

    loyaltyInput = createInput(
        "Enter loyalty points", "[0-9]*", "0"
    );

    payment->addWidget(createLabel(
        "Apply Loyalty Points", "cartItemName"
    ));

    payment->addWidget(loyaltyBalanceLabel);
    payment->addWidget(loyaltyInput);
    payment->addSpacing(10);
    creditBalanceLabel = createLabel("", "cartSummaryText");

    creditInput = createInput(
        "Enter account credit ($)",
        "[0-9]*(\\.[0-9]{0,2})?",
        "0.00"
    );

    payment->addWidget(createLabel(
        "Apply Account Credit", "cartItemName"
    ));

    payment->addWidget(creditBalanceLabel);
    payment->addWidget(creditInput);

    //pay summary
    QVBoxLayout* summary = createCard(layout, "Payment Summary");

    subtotalLabel = addRow(summary, "Subtotal");
    taxLabel = addRow(summary, "Tax (15%)");
    loyaltyDiscountLabel = addRow(summary, "Loyalty Discount");
    creditUsedLabel = addRow(summary, "Account Credit");

    QFrame* divider = new QFrame();
    divider->setObjectName("cartDivider");
    divider->setFixedHeight(1);

    summary->addWidget(divider);
    amountDueLabel = addRow(summary, "Amount Due");
    amountDueLabel->setObjectName("cartTotal");

    loyaltyEarnedLabel = createLabel(
        "Loyalty points earned: 0", "cartSummaryText"
    );

    summary->addWidget(loyaltyEarnedLabel);

    //error/confirmation
    errorLabel = createLabel("", "errorLabel");
    errorLabel->setWordWrap(true);
    errorLabel->setAlignment(Qt::AlignCenter);
    errorLabel->hide();

    confirmButton = new QPushButton("Confirm Order");
    confirmButton->setObjectName("cartCheckoutButton");
    confirmButton->setFixedHeight(55);
    confirmButton->setEnabled(false);

    layout->addWidget(errorLabel);
    layout->addWidget(confirmButton);

    centered->addStretch();
    centered->addWidget(content, 10);
    centered->addStretch();

    scroll->setWidget(container);
    mainLayout->addWidget(scroll, 1);
}

//more buttons yippee
void CheckoutPage::setupConnections()
{
    connect(
        backButton, 
        &QPushButton::clicked,
        this, 
        &CheckoutPage::backRequested
    );

    connect(
        logoutButton, 
        &QPushButton::clicked,
        this, 
        &CheckoutPage::logoutRequested
    );

    connect(
        loyaltyInput, 
        &QLineEdit::textChanged,
        this, 
        &CheckoutPage::updatePaymentSummary
    );

    connect(
        creditInput, 
        &QLineEdit::textChanged,
        this,
        &CheckoutPage::updatePaymentSummary
    );

    connect(
        confirmButton, 
        &QPushButton::clicked, 
        this, 
        [this]()
        {
            updatePaymentSummary();

            if (paymentValid && hasItems)
                emit confirmRequested(loyaltyUsed, creditUsed);
        }
    );
}

//load the balances
void CheckoutPage::clearOrderDetails()
{
    while (QLayoutItem* item = orderLayout->takeAt(0))
    {
        if (item->layout())
        {
            while (QLayoutItem* child = item->layout()->takeAt(0))
            {
                delete child->widget();
                delete child;
            }
        }
        else
        {
            delete item->widget();
        }

        delete item;
    }
}

void CheckoutPage::refreshCheckout(
    const QMap<MenuItemId, quint16>& cart,
    Money::Dollars loyaltyPoints,
    Money::Cents accountCredit
)
{
    clearOrderDetails();

    availableLoyalty = loyaltyPoints;
    availableCredit = accountCredit;

    subtotal = 0;
    hasItems = false;

    //show cart items
    for (auto it = cart.constBegin(); it != cart.constEnd(); ++it)
    {
        const MenuItem* item = session().getMenu().value(it.key(), nullptr);

        if (!item || it.value() == 0)
            continue;

        Money::Cents total = item->getPrice() * it.value();

        subtotal += total;
        hasItems = true;

        addRow(
            orderLayout,
            QString("%1 x %2").arg(item->getName()).arg(it.value()),
            formatMoney(total)
        );
    }

    if (!hasItems)
        orderLayout->addWidget(new QLabel("Your cart is empty..."));

    //display actual balances
    Money::Dollars maxLoyalty = qMin(
        availableLoyalty,
        Money::toDollarsRoundedDown(subtotal / 2)
    );

    loyaltyBalanceLabel->setText(
        QString("Available: %1 points | Maximum redeemable: %2")
            .arg(availableLoyalty)
            .arg(maxLoyalty)
    );

    creditBalanceLabel->setText(
        "Available: " + formatMoney(availableCredit)
    );

    //reset payment entries
    {
        QSignalBlocker blockLoyalty(loyaltyInput);
        QSignalBlocker blockCredit(creditInput);

        loyaltyInput->setText("0");
        creditInput->setText("0.00");
    }

    updatePaymentSummary();
}

//make sure payment actually works
bool CheckoutPage::validatePayment()
{
    errorLabel->hide();
    errorLabel->clear();

    if (!hasItems)
        return false;

    QString points = loyaltyInput->text().trimmed();
    QString credit = creditInput->text().trimmed();

    if (points.isEmpty())
        points = "0";

    if (credit.isEmpty())
        credit = "0";

    auto fail = [this](const QString& message)
    {
        showError(message);
        return false;
    };

    //make sure input format is actually right 
    //points --> non neg whole num
    //credit --> non neg with -+ 2 decimal
    if (!QRegularExpression("^[0-9]+$").match(points).hasMatch() ||
        !QRegularExpression("^(?:[0-9]+(?:\\.[0-9]{0,2})?|\\.[0-9]{1,2})$").match(credit).hasMatch())
    {
        return fail("Sorry bud please enter valid payment amounts");
    }

    //convert loyalty points
    bool works;
    quint64 enteredPoints = points.toULongLong(&works);
    if (!works || enteredPoints > availableLoyalty)
        return fail("Sorry bud not enough points");

    if (enteredPoints > Money::toDollarsRoundedDown(subtotal / 2))
        return fail("Sorry bud cant be more than half");

    //convert account cred to cents
    QString dollars = credit.section('.', 0, 0);
    QString cents = credit.section('.', 1, 1);

    if (dollars.isEmpty())
        dollars = "0";

    cents = cents.leftJustified(2, '0');

    bool dollarsWorks;
    bool centsWorks;

    quint64 d = dollars.toULongLong(&dollarsWorks);
    quint64 c = cents.toULongLong(&centsWorks);

    if (!dollarsWorks || !centsWorks ||
        d > (std::numeric_limits<Money::Cents>::max() - c) / 100)
    {
        return fail("Sorry bud invalid account credit amount");
    }

    Money::Cents enteredCredit = d * 100 + c;

    if (enteredCredit > availableCredit)
        return fail("Sorry bud not enough account credit.");

    Money::Cents remainingSubtotal =
        subtotal - Money::toCents(
            static_cast<Money::Dollars>(enteredPoints)
        );

    if (enteredCredit > remainingSubtotal)
        return fail("sorry bud account credit exceeds remaining total (WE AIN PAYING YOU)");

    //save the values if validated
    loyaltyUsed = static_cast<Money::Dollars>(enteredPoints);
    creditUsed = enteredCredit;

    return true;
}

//YEAH THIS PART DONT REALLY WORK YET BUT LIKE ILL GET TO IT YKNOW...
void CheckoutPage::updatePaymentSummary()
{
    paymentValid = validatePayment();
    confirmButton->setEnabled(paymentValid && hasItems);

    //holy omegalol do i feel FANCY using the ternary operator
    Order::Numbers numbers = Order::computeNumbers(
        subtotal,
        paymentValid ? loyaltyUsed : 0,
        paymentValid ? creditUsed : 0
    );

    subtotalLabel->setText(formatMoney(numbers.price));
    taxLabel->setText(formatMoney(numbers.tax));

    if (!paymentValid)
    {
        loyaltyDiscountLabel->setText("-");
        creditUsedLabel->setText("-");
        amountDueLabel->setText("-");
        loyaltyEarnedLabel->setText("Loyalty points earned: -");
        return;
    }

    loyaltyDiscountLabel->setText(
        "-" + formatMoney(Money::toCents(loyaltyUsed))
    );

    creditUsedLabel->setText(
        "-" + formatMoney(creditUsed)
    );

    amountDueLabel->setText(
        formatMoney(numbers.amountCharged)
    );

    loyaltyEarnedLabel->setText(
        QString("Loyalty points earned: %1")
            .arg(numbers.loyaltyPointsEarned)
    );
}

void CheckoutPage::showError(const QString& message)
{
    errorLabel->setText(message);
    errorLabel->show();
}

CustomerSessionControl& CheckoutPage::session() {
    return *dynamic_cast<CustomerSessionControl*>(mainWindow.getSession().value());
}
