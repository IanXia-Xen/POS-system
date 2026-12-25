#include "interface/customerpage.h"
#include "interface/menuitemholder.h"
#include "interface/cartpage.h"
#include "interface/checkoutpage.h"
#include "applicationcontrol/usersessioncontrol.h"
#include "storage/customeraccount.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QScrollArea>
#include <QFrame>
#include "interface/mainwindow.h"

CustomerPage::CustomerPage(QWidget* parent)
    : QWidget(parent)
    , mainWindow(*dynamic_cast<MainWindow*>(parent))
{
    setObjectName("customerPage");
    setAttribute(Qt::WA_StyledBackground, true);

    setupUI();
    setupConnections();

    displayMenu();
    updateCartSummary();
}

void CustomerPage::setupUI()
{

    //btw reference for this was the menu in 
    //https://medium.com/design-bootcamp/the-psychology-behind-mcdonalds-2-billion-self-serve-kiosks-33901c46d024
    QVBoxLayout* rootLayout = new QVBoxLayout(this);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);

    customerPages = new QStackedWidget(this);
    rootLayout->addWidget(customerPages);

    menuPage = new QWidget(customerPages);
    menuPage->setObjectName("menuPage");
    menuPage->setAttribute(Qt::WA_StyledBackground, true);

    QVBoxLayout* mainLayout = new QVBoxLayout(menuPage);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(15);

    QFrame* header = new QFrame(menuPage);
    header->setObjectName("header");

    QVBoxLayout* headerLayout = new QVBoxLayout(header);

    QLabel* title = new QLabel("JIM's DragonEnd Cafe", header);
    title->setObjectName("titleLabel");

    QLabel* subtitle = new QLabel(
        "Order as much as you want so long as you can afford it >:)",
        header
    );

    subtitle->setObjectName("subtitleLabel");

    headerLayout->addWidget(title);
    headerLayout->addWidget(subtitle);

    mainLayout->addWidget(header);

    QHBoxLayout* contentLayout = new QHBoxLayout();

    QFrame* sidebar = new QFrame(menuPage);
    sidebar->setObjectName("sidebar");
    sidebar->setFixedWidth(220);

    QVBoxLayout* sidebarLayout = new QVBoxLayout(sidebar);

    QLabel* sidebarTitle = new QLabel("Categories", sidebar);
    sidebarTitle->setObjectName("sectionTitle");

    allButton = new QPushButton("All Items", sidebar);
    sandwichButton = new QPushButton("Sandwiches", sidebar);

    hotBeverageButton =
        new QPushButton("Hot Beverages", sidebar);

    coldBeverageButton =
        new QPushButton("Cold Beverages", sidebar);

    accountButton = new QPushButton("My Account", sidebar);
    historyButton = new QPushButton("Order History", sidebar);
    logoutButton = new QPushButton("Log Out", sidebar);

    logoutButton->setObjectName("logoutButton");

    sidebarLayout->addWidget(sidebarTitle);
    sidebarLayout->addWidget(allButton);
    sidebarLayout->addWidget(sandwichButton);
    sidebarLayout->addWidget(hotBeverageButton);
    sidebarLayout->addWidget(coldBeverageButton);

    sidebarLayout->addStretch();

    sidebarLayout->addWidget(accountButton);
    sidebarLayout->addWidget(historyButton);
    sidebarLayout->addWidget(logoutButton);

    contentLayout->addWidget(sidebar);

    //actual menu area
    QWidget* menuArea = new QWidget(menuPage);

    QVBoxLayout* menuAreaLayout =
        new QVBoxLayout(menuArea);

    categoryLabel = new QLabel("All Items", menuArea);
    categoryLabel->setObjectName("sectionTitle");

    menuAreaLayout->addWidget(categoryLabel);

    //turns out if you dont implement the scroll it will crash because it expands past the window size lmao 
    QScrollArea* scrollArea = new QScrollArea(menuArea);

    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);

    menuContainer = new QWidget();
    menuContainer->setObjectName("menuContainer");

    menuGridLayout = new QGridLayout(menuContainer);

    menuGridLayout->setSpacing(15);
    menuGridLayout->setAlignment(Qt::AlignTop);

    scrollArea->setWidget(menuContainer);

    menuAreaLayout->addWidget(scrollArea);

    contentLayout->addWidget(menuArea, 1);

    mainLayout->addLayout(contentLayout, 1);

    //bottom part so i can implement check out later 
    QFrame* bottomBar = new QFrame(menuPage);
    bottomBar->setObjectName("bottomBar");

    QHBoxLayout* bottomLayout = new QHBoxLayout(bottomBar);

    totalLabel = new QLabel("Subtotal: $0.00", bottomBar);
    totalLabel->setObjectName("totalLabel");

    cartButton = new QPushButton("View Cart", bottomBar);
    cartButton->setObjectName("cartButton");
    cartButton->setFixedSize(170, 50);

    checkoutButton = new QPushButton("Checkout", bottomBar);
    checkoutButton->setObjectName("checkoutButton");
    checkoutButton->setEnabled(false);
    checkoutButton->setFixedSize(170, 50);

    bottomLayout->addWidget(totalLabel);
    bottomLayout->addStretch();
    bottomLayout->addWidget(cartButton);
    bottomLayout->addWidget(checkoutButton);

    mainLayout->addWidget(bottomBar);

    //cart menu cehcekout stuff
    cartPage = new CartPage(parentWidget());
    checkoutPage = new CheckoutPage(parentWidget());

    customerPages->addWidget(menuPage);
    customerPages->addWidget(cartPage);
    customerPages->addWidget(checkoutPage);
    customerPages->setCurrentWidget(menuPage);
}

//idk buttons cba with comments you can figure it out yourself
void CustomerPage::setupConnections()
{
    connect(
        allButton,
        &QPushButton::clicked,
        this,
        &CustomerPage::showAllItems
    );

    connect(
        sandwichButton,
        &QPushButton::clicked,
        this,
        &CustomerPage::showSandwiches
    );

    connect(
        hotBeverageButton,
        &QPushButton::clicked,
        this,
        &CustomerPage::showHotBeverages
    );

    connect(
        coldBeverageButton,
        &QPushButton::clicked,
        this,
        &CustomerPage::showColdBeverages
    );

    connect(
        logoutButton,
        &QPushButton::clicked,
        this,
        &CustomerPage::logoutRequested
    );

    connect(
        accountButton,
        &QPushButton::clicked,
        this,
        &CustomerPage::accountRequested
    );

    connect(
        historyButton,
        &QPushButton::clicked,
        this,
        &CustomerPage::historyRequested
    );

    connect(
        cartButton,
        &QPushButton::clicked,
        this,
        &CustomerPage::showCart
    );

    connect(
        checkoutButton,
        &QPushButton::clicked,
        this,
        &CustomerPage::showCheckout
    );

    connect(
        cartPage,
        &CartPage::checkoutRequested,
        this,
        &CustomerPage::showCheckout
    );

    connect(
        checkoutPage,
        &CheckoutPage::backRequested,
        this,
        &CustomerPage::returnFromCheckout
    );

    connect(
        checkoutPage,
        &CheckoutPage::logoutRequested,
        this,
        &CustomerPage::logoutRequested
    );

    connect(
        checkoutPage, 
        &CheckoutPage::confirmRequested,
        this,
        &CustomerPage::completeOrderRequested
    );

    connect(
        cartPage,
        &CartPage::backRequested,
        this,
        &CustomerPage::showMenu
    );

    connect(
        cartPage,
        &CartPage::increaseRequested,
        this,
        &CustomerPage::addToCart
    );

    connect(
        cartPage,
        &CartPage::decreaseRequested,
        this,
        &CustomerPage::decreaseQuantity
    );

    connect(
        cartPage,
        &CartPage::removeRequested,
        this,
        &CustomerPage::removeFromCart
    );

    connect(
        cartPage,
        &CartPage::clearRequested,
        this,
        &CustomerPage::clearCart
    );
}

void CustomerPage::showAllItems()
{
    categoryLabel->setText("All Items");
    displayMenu();
}

void CustomerPage::showSandwiches()
{
    categoryLabel->setText("Sandwiches");
    displayMenu(MenuCategory::Sandwich);
}

void CustomerPage::showHotBeverages()
{
    categoryLabel->setText("Hot Beverages");
    displayMenu(MenuCategory::HotBeverage);
}

void CustomerPage::showColdBeverages()
{
    categoryLabel->setText("Cold Beverages");
    displayMenu(MenuCategory::ColdBeverage);
}

//edit: revamped displaymenu to use actual menu data instead of preview data that i put for testing
void CustomerPage::displayMenu(
    std::optional<MenuCategory> category
)
{
    clearMenu();

    int index = 0;
    const int columns = 3;

    //get all items from menu and display them in a grid layout
    for (const MenuItem* item : session().getMenu())
    {
        //filter by cat if requested and create card using storage data
        if (category.has_value() &&
            item->getCategory() != category.value())
        {
            continue;
        }

        MenuItemCard* card = new MenuItemCard(
            item->getId(),
            item->getName(),
            item->getPrice(),
            QString(),
            menuContainer
        );

        connect(
            card,
            &MenuItemCard::addRequested,
            this,
            &CustomerPage::addToCart
        );

        int row = index / columns;
        int column = index % columns;

        menuGridLayout->addWidget(
            card,
            row,
            column
        );

        index++;
    }
}

void CustomerPage::clearMenu()
{
    QLayoutItem* item;

    while (
        (item = menuGridLayout->takeAt(0)) != nullptr
    )
    {
        delete item->widget();
        delete item;
    }
}

void CustomerPage::addToCart(MenuItemId id)
{
    //makesure it actually exists and prevent overflow (exceeding max value --> quint16)
    //jk i think the limit is 99 so change to that
    if (!session().getMenu().contains(id)) {
        return;
    }

    if (cart.value(id, 0) >= 99) {
        return;
    }

    cart[id]++;

    updateCartSummary();
    emit addItemRequested(id);
}

const QMap<MenuItemId, quint16>&
CustomerPage::getCart() const
{
    return cart;
}

Money::Cents CustomerPage::getSubtotal()
{
    Money::Cents subtotal = 0;

    //iterate through cart and calc total using actual menu info from storage
    for (auto it = cart.constBegin();
         it != cart.constEnd();
         ++it)
    {
        MenuItemId id = it.key();
        quint16 quantity = it.value();

        const MenuItem* item = session().getMenu().value(id, nullptr);

        if (item != nullptr) {
            subtotal += item->getPrice() * quantity;
        }
    }

    return subtotal;
}

void CustomerPage::updateCartSummary()
{
    Money::Cents subtotal = getSubtotal();

    //count num items and update total label
    int itemCount = 0;

    for (quint16 quantity : cart) {
        itemCount += quantity;
    }

    totalLabel->setText(
        QString("Subtotal: $%1")
            .arg(subtotal / 100.0, 0, 'f', 2)
    );

    cartButton->setText(
        QString("View Cart (%1)").arg(itemCount)
    );

    //IN CASE THERES ANY SILLIES WHO TRIES TO CHECKOUT WITH AN EMPTY CART 
    checkoutButton->setEnabled(!cart.isEmpty());

    if (customerPages->currentWidget() == cartPage) {
        cartPage->refreshCart(cart);
    }
}

CustomerSessionControl& CustomerPage::session() {
    return *dynamic_cast<CustomerSessionControl*>(mainWindow.getSession().value());
}

void CustomerPage::decreaseQuantity(MenuItemId id)
{
    if (!cart.contains(id)) {
        return;
    }

    //remove if 0
    if (cart.value(id) <= 1) {
        cart.remove(id);
    }
    else {
        cart[id]--;
    }

    updateCartSummary();
}

void CustomerPage::removeFromCart(MenuItemId id)
{
    cart.remove(id);
    updateCartSummary();
}

void CustomerPage::clearCart()
{
    cart.clear();
    updateCartSummary();
}

void CustomerPage::showCart()
{
    cartPage->refreshCart(cart);
    customerPages->setCurrentWidget(cartPage);
}

void CustomerPage::showMenu()
{
    customerPages->setCurrentWidget(menuPage);
    updateCartSummary();
}

void CustomerPage::showCheckout()
{
    if (cart.isEmpty()) {
        return;
    }

    //get logged in customer and balance infos from storage
    const CustomerAccount* customer =
        dynamic_cast<const CustomerAccount*>(
            &session().getUser()
        );

    if (customer == nullptr) {
        return;
    }

    Money::Dollars loyaltyPoints =
        customer->getLoyaltyPoints();

    Money::Cents accountCredit =
        customer->getAccountCredit();

    //easy return --> like ifyou got there from menu, you should go back to menu page and not like cart or smth 
    previousPage = customerPages->currentWidget();
    checkoutPage->refreshCheckout(
        cart,
        loyaltyPoints,
        accountCredit
    );

    customerPages->setCurrentWidget(checkoutPage);
}

//the easy return thing
void CustomerPage::returnFromCheckout()
{
    if (previousPage != nullptr) {
        customerPages->setCurrentWidget(previousPage);
    }
    else {
        customerPages->setCurrentWidget(menuPage);
    }
}

void CustomerPage::handleOrderSuccess()
{
    clearCart();
    showMenu();
    previousPage = nullptr;
}

void CustomerPage::handleOrderFailure(
    const QString& message)
{
    checkoutPage->showError(message);
}
