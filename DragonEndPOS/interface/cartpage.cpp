#include "interface/cartpage.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QScrollArea>
#include <QFrame>
#include <QMessageBox>
#include <QPixmap>
#include <QSizePolicy>

#include "interface/mainwindow.h"

CartPage::CartPage(QWidget* parent)
    : QWidget(parent)
    , mainWindow(*dynamic_cast<MainWindow*>(parent))
{
    setObjectName("cartPage");
    setAttribute(Qt::WA_StyledBackground, true);

    setupUI();
    setupConnections();
}

void CartPage::setupUI()
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    mainLayout->setContentsMargins(25, 20, 25, 20);
    mainLayout->setSpacing(20);

    //Header portion with back and logout 
    QHBoxLayout* headerLayout = new QHBoxLayout();

    backButton = new QPushButton(
        QStringLiteral("\u2190"), this
    );

    backButton->setObjectName("cartBackButton");
    backButton->setFixedSize(50, 50);
    backButton->setToolTip("Return to menu");

    QLabel* title = new QLabel("My Order", this);
    title->setObjectName("cartTitle");
    title->setAlignment(Qt::AlignCenter);

    logoutButton = new QPushButton("Log Out", this);
    logoutButton->setObjectName("cartLogoutButton");
    logoutButton->setFixedWidth(100);

    QWidget* leftHeader = new QWidget(this);
    leftHeader->setFixedWidth(100);

    QHBoxLayout* leftLayout = new QHBoxLayout(leftHeader);

    leftLayout->setContentsMargins(0, 0, 0, 0);
    leftLayout->addWidget(backButton);
    leftLayout->addStretch();

    headerLayout->addWidget(leftHeader);
    headerLayout->addWidget(title, 1);
    headerLayout->addWidget(logoutButton);

    mainLayout->addLayout(headerLayout);

    //cart items and summary
    QWidget* contentArea = new QWidget(this);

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

    cartLayout = new QVBoxLayout(cartContainer);
    cartLayout->setContentsMargins(0, 0, 0, 0);
    cartLayout->setSpacing(12);
    cartLayout->setAlignment(Qt::AlignTop);

    scrollArea->setWidget(cartContainer);

    contentLayout->addWidget(scrollArea, 1);


    //stuff i wish these apps would have cause sometimes group orders go kinda crazy 
    QHBoxLayout* actionLayout = new QHBoxLayout();
    itemCountLabel = new QLabel(
        "0 items in your order",
        contentArea
    );

    itemCountLabel->setObjectName("cartItemCount");
    clearButton = new QPushButton(
        "Clear Cart", contentArea
    );

    clearButton->setObjectName("clearCartButton");
    actionLayout->addWidget(itemCountLabel);
    actionLayout->addStretch();
    actionLayout->addWidget(clearButton);

    contentLayout->addLayout(actionLayout);

    //summary with total and all that 
    QFrame* summary = new QFrame(contentArea);
    summary->setObjectName("cartSummary");

    QVBoxLayout* summaryLayout =
        new QVBoxLayout(summary);

    summaryLayout->setContentsMargins(20, 20, 20, 20);
    summaryLayout->setSpacing(15);

    QLabel* summaryTitle = new QLabel(
        "Order Summary", summary
    );

    summaryTitle->setObjectName("cartSummaryTitle");
    summaryLayout->addWidget(summaryTitle);

    QHBoxLayout* subtotalLayout = new QHBoxLayout();

    QLabel* subtotalText = new QLabel(
        "Subtotal", summary
    );

    subtotalText->setObjectName("cartSummaryText");
    subtotalLabel = new QLabel("$0.00", summary);
    subtotalLabel->setObjectName("cartSubtotal");
    subtotalLayout->addWidget(subtotalText);
    subtotalLayout->addStretch();
    subtotalLayout->addWidget(subtotalLabel);
    summaryLayout->addLayout(subtotalLayout);

    //turns out i need to 
    QFrame* divider = new QFrame(summary);
    divider->setObjectName("cartDivider");
    divider->setFixedHeight(1);
    summaryLayout->addWidget(divider);

    //total pre tax
    QHBoxLayout* totalLayout = new QHBoxLayout();

    QLabel* totalText = new QLabel(
        "Total before tax", summary
    );

    totalText->setObjectName("cartTotalText");
    totalLabel = new QLabel("$0.00", summary);
    totalLabel->setObjectName("cartTotal");
    totalLayout->addWidget(totalText);
    totalLayout->addStretch();
    totalLayout->addWidget(totalLabel);
    summaryLayout->addLayout(totalLayout);
    contentLayout->addWidget(summary);

    //checkout button --> brings to payment where tax should be included 
    checkoutButton = new QPushButton(
        "Proceed to Checkout",
        contentArea
    );

    checkoutButton->setObjectName("cartCheckoutButton");
    checkoutButton->setFixedHeight(55);
    clearButton->setEnabled(false);
    checkoutButton->setEnabled(false);
    contentLayout->addWidget(checkoutButton);

    //turns out if you dont manually center, things do not look in place :)
    QHBoxLayout* centeredLayout = new QHBoxLayout();
    centeredLayout->addStretch();
    centeredLayout->addWidget(contentArea, 10);
    centeredLayout->addStretch();

    mainLayout->addLayout(centeredLayout, 1);
}

void CartPage::setupConnections()
{
    connect(
        backButton,
        &QPushButton::clicked,
        this,
        &CartPage::backRequested
    );

    connect(
        logoutButton,
        &QPushButton::clicked,
        this,
        &CartPage::logoutRequested
    );

    connect(
        checkoutButton,
        &QPushButton::clicked,
        this,
        &CartPage::checkoutRequested
    );

    connect(
        clearButton,
        &QPushButton::clicked,
        this,
        [this]() {

            QMessageBox::StandardButton reply =
                QMessageBox::question(
                    this,
                    "Clear Cart",
                    "ARE YOU SURE YOU WANT TO CLEAR THE CART AFTER SPENDING ALL THAT TIME???",
                    QMessageBox::Yes | QMessageBox::No,
                    QMessageBox::No
                );

            if (reply == QMessageBox::Yes) {
                emit clearRequested();
            }
        }
    );
}

void CartPage::createCartRow(
    MenuItemId id,
    quint16 quantity
)
{

    const MenuItem* item = session().getMenu().value(id, nullptr);

    if (item == nullptr || quantity == 0) {
        return;
    }

    QFrame* row = new QFrame(cartContainer);

    row->setObjectName("cartRow");

    //all cart rows are same
    row->setFixedHeight(100);
    row->setSizePolicy(
        QSizePolicy::Expanding,
        QSizePolicy::Fixed
    );

    QHBoxLayout* rowLayout = new QHBoxLayout(row);

    rowLayout->setContentsMargins(15, 15, 15, 15);
    rowLayout->setSpacing(15);

    //need to do this later --> I WILL DRAW THEM OR GET SOMEOEN ELSE TO DRAW THEM 
    //imma be real though this is just in theory how i expect it should work --> not actually sure tho once i actually put in images
    QLabel* imageLabel = new QLabel(row);
    imageLabel->setObjectName("cartItemImage");
    imageLabel->setFixedSize(80, 80);
    imageLabel->setAlignment(Qt::AlignCenter);

    QString imagePath = getImagePath(id);
    QPixmap image(imagePath);

    if (!image.isNull())
    {
        imageLabel->setPixmap(
            image.scaled(
                80,
                80,
                Qt::KeepAspectRatio,
                Qt::SmoothTransformation
            )
        );
    }
    else
    {
        imageLabel->setText("No Image");
    }

    //item info 
    QVBoxLayout* itemLayout = new QVBoxLayout();

    itemLayout->setSpacing(4);

    QLabel* itemName = new QLabel(
        item->getName(), row
    );

    itemName->setObjectName("cartItemName");
    itemName->setSizePolicy(
        QSizePolicy::Ignored,
        QSizePolicy::Preferred
    );

    itemName->setToolTip(item->getName());
    QLabel* unitPrice = new QLabel(
        QString("$%1 each")
            .arg(item->getPrice() / 100.0, 0, 'f', 2),
        row
    );

    unitPrice->setObjectName("cartUnitPrice");
    Money::Cents itemTotal =
        item->getPrice() * quantity;

    QLabel* itemTotalLabel = new QLabel(
        QString("$%1")
            .arg(itemTotal / 100.0, 0, 'f', 2),
        row
    );

    itemTotalLabel->setObjectName("cartItemTotal");
    itemLayout->addWidget(itemName);
    itemLayout->addWidget(unitPrice);
    itemLayout->addWidget(itemTotalLabel);

    //quantity
    QWidget* quantityBox = new QWidget(row);
    quantityBox->setFixedWidth(140);

    QHBoxLayout* quantityLayout =
        new QHBoxLayout(quantityBox);

    quantityLayout->setContentsMargins(0, 0, 0, 0);
    quantityLayout->setSpacing(10);

    //decrease
    QPushButton* minusButton = new QPushButton("-", quantityBox);
    minusButton->setObjectName("quantityButton");
    minusButton->setFixedSize(32, 32);

    //curr
    QLabel* quantityLabel = new QLabel(
        QString::number(quantity),
        quantityBox
    );

    quantityLabel->setObjectName("quantityLabel");
    quantityLabel->setFixedWidth(30);
    quantityLabel->setAlignment(Qt::AlignCenter);

    //increase
    QPushButton* plusButton =new QPushButton("+", quantityBox);
    plusButton->setObjectName("quantityButton");
    plusButton->setFixedSize(32, 32);
    plusButton->setEnabled(quantity < 99);

    quantityLayout->addStretch();
    quantityLayout->addWidget(minusButton);
    quantityLayout->addWidget(quantityLabel);
    quantityLayout->addWidget(plusButton);
    quantityLayout->addStretch();

    //item stuff
    rowLayout->addWidget(imageLabel);
    rowLayout->addLayout(itemLayout, 1);
    rowLayout->addWidget(quantityBox);

    connect(
        minusButton,
        &QPushButton::clicked,
        this,
        [this, id]() {
            emit decreaseRequested(id);
        }
    );

    connect(
        plusButton,
        &QPushButton::clicked,
        this,
        [this, id]() {
            emit increaseRequested(id);
        }
    );

    cartLayout->addWidget(row);
}

//what i imagine the image nonsense will be but like i really dunno how we gonna do this
QString CartPage::getImagePath(MenuItemId id) const
{
    Q_UNUSED(id);

    return QString();
}

void CartPage::clearRows()
{
    QLayoutItem* item;

    while (
        (item = cartLayout->takeAt(0)) != nullptr
    )
    {
        if (item->widget() != nullptr)
        {
            item->widget()->hide();

            item->widget()->deleteLater();
        }

        delete item;
    }
}


CustomerSessionControl& CartPage::session() {
    return *dynamic_cast<CustomerSessionControl*>(mainWindow.getSession().value());
}

void CartPage::refreshCart(
    const QMap<MenuItemId, quint16>& cart
)
{
    clearRows();

    Money::Cents subtotal = 0;
    quint64 itemCount = 0;

    //iterate to display all 
    for (auto it = cart.constBegin();
         it != cart.constEnd();
         ++it)
    {
        MenuItemId id = it.key();
        quint16 quantity = it.value();

        const MenuItem* item = session().getMenu().value(id, nullptr);

        if (item == nullptr || quantity == 0) {
            continue;
        }

        createCartRow(id, quantity);

        subtotal += item->getPrice() * quantity;

        itemCount += quantity;
    }

    //msg when empty
    if (itemCount == 0)
    {
        QLabel* emptyLabel = new QLabel(
            "Your cart is empty.",
            cartContainer
        );

        emptyLabel->setObjectName("emptyCartLabel");

        emptyLabel->setAlignment(Qt::AlignCenter);

        cartLayout->addWidget(emptyLabel);
    }

    //upodate num items
    itemCountLabel->setText(
        QString("%1 items in your order")
            .arg(itemCount)
    );

    //update total
    subtotalLabel->setText(
        QString("$%1")
            .arg(subtotal / 100.0, 0, 'f', 2)
    );

    totalLabel->setText(
        QString("$%1")
            .arg(subtotal / 100.0, 0, 'f', 2)
    );

    //cant use these while its empty
    clearButton->setEnabled(itemCount > 0);
    checkoutButton->setEnabled(itemCount > 0);
}
