#include "managerpage.h"

#include <QScrollArea>
#include <QLineEdit>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QTimer>

#include "interface/menuitempriceholder.h"
#include "applicationcontrol/setmenuitempricecontrol.h"
#include "interface/mainwindow.h"

ManagerPage::ManagerPage(QWidget *parent)
    : QWidget(parent)
    , mainWindow(*dynamic_cast<MainWindow*>(parent))
{
    setupUi();
    displayMenu();
}

void ManagerPage::setupUi() {
    setObjectName("managerPage");
    setAttribute(Qt::WA_StyledBackground, true);

    QVBoxLayout* rootLayout = new QVBoxLayout(this);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);

    QWidget* rootWidget = new QWidget(this);
    rootLayout->addWidget(rootWidget);

    QVBoxLayout* mainLayout = new QVBoxLayout(rootWidget);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(15);

    header = new UserHeader(session().getManager(), rootWidget);
    mainLayout->addWidget(header);
    connect(
        header,
        &UserHeader::logout,
        this,
        &ManagerPage::logoutRequested
    );

    menuPage = new QWidget(rootWidget);

    QHBoxLayout* contentLayout = new QHBoxLayout(menuPage);

    QFrame* sidebar = new QFrame(menuPage);

    sidebar->setObjectName("sidebar");
    sidebar->setFixedWidth(220);

    QVBoxLayout* sidebarLayout = new QVBoxLayout(sidebar);

    QLabel* sidebarTitle = new QLabel("Categories", sidebar);
    sidebarTitle->setObjectName("sectionTitle");

    allButton = new QPushButton("All Items", sidebar);
    sandwichButton = new QPushButton("Sandwiches", sidebar);
    hotBeverageButton = new QPushButton("Hot Beverages", sidebar);
    coldBeverageButton = new QPushButton("Cold Beverages", sidebar);

    connect(allButton, &QPushButton::clicked, this, [this]() {
        this->currentCategory = {};
        this->displayMenu();
    });

    connect(sandwichButton, &QPushButton::clicked, this, [this]() {
        this->currentCategory = MenuCategory::Sandwich;
        this->displayMenu();
    });

    connect(hotBeverageButton, &QPushButton::clicked, this, [this]() {
        this->currentCategory = MenuCategory::HotBeverage;
        this->displayMenu();
    });

    connect(coldBeverageButton, &QPushButton::clicked, this, [this]() {
        this->currentCategory = MenuCategory::ColdBeverage;
        this->displayMenu();
    });

    sidebarLayout->addWidget(sidebarTitle);
    sidebarLayout->addWidget(allButton);
    sidebarLayout->addWidget(sandwichButton);
    sidebarLayout->addWidget(hotBeverageButton);
    sidebarLayout->addWidget(coldBeverageButton);
    sidebarLayout->addStretch();
    contentLayout->addWidget(sidebar);

    QWidget* menuArea = new QWidget(menuPage);

    QVBoxLayout* menuAreaLayout = new QVBoxLayout(menuArea);

    categoryLabel = new QLabel("All Items", menuArea);
    categoryLabel->setObjectName("sectionTitle");

    menuAreaLayout->addWidget(categoryLabel);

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
    contentLayout->addWidget(menuArea);

    mainLayout->addWidget(menuPage);

    bottomBar = new QFrame(menuPage);
    bottomBar->setObjectName("bottomBar");

    bottomLayout = new QHBoxLayout(bottomBar);
    editingLabel = new QLabel("Nothing Selected", bottomBar);
    bottomLayout->addWidget(editingLabel);

    mainLayout->addWidget(bottomBar);
}

void ManagerPage::displayMenu() {
    MainWindow::clearLayout(menuGridLayout);

    int index = 0;
    const int columns = 3;

    for (const MenuItem* item : session().getMenu()) {
        if (this->currentCategory.has_value() && item->getCategory() != this->currentCategory.value()) {
            continue;
        }

        MenuItemPriceCard* card = new MenuItemPriceCard(
            item->getId(),
            item->getName(),
            item->getPrice(),
            menuContainer
        );

        connect(card, &MenuItemPriceCard::editRequested, this, [this](MenuItemId item) {
            this->handleEditRequested(item);
        });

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

void ManagerPage::handleEditRequested(MenuItemId item) {
    MainWindow::clearLayout(bottomLayout);

    editingLabel = new QLabel(QString("Editing %1").arg(session().getMenu()[item]->getName()), bottomBar);
    bottomLayout->addWidget(editingLabel);
    bottomLayout->addStretch();
    QLineEdit* newPriceInput = new QLineEdit(bottomBar);
    newPriceInput->setPlaceholderText("0.00");
    bottomLayout->addWidget(newPriceInput);
    QPushButton* setPriceButton = new QPushButton("Set New Price", bottomBar);
    bottomLayout->addWidget(setPriceButton);
    connect(setPriceButton, &QPushButton::clicked, this, [this, item, newPriceInput]() {
        QString newPrice = newPriceInput->text().trimmed();
        if (!QRegularExpression("^(?:[0-9]+(?:\\.[0-9]{0,2})?|\\.[0-9]{1,2})$").match(newPrice).hasMatch()) {
            editingLabel->setText("Not a valid price");
            QTimer::singleShot(3000, this, [this, item]() {
                editingLabel->setText(QString("Editing %1").arg(this->session().getMenu()[item]->getName()));
            });
            return;
        }

        QString dollars = newPrice.section('.', 0, 0);
        QString cents = newPrice.section('.', 1, 1);
        Money::Cents newPriceMoney = dollars.toULongLong() * 100;
        if (!cents.isEmpty()) {
            newPriceMoney += cents.toULongLong();
        }

        SetMenuItemPriceControl& setMenuItemPriceControl = session().prepareSetMenuItemPriceControl(item);
        connect(&setMenuItemPriceControl, &SetMenuItemPriceControl::success, this, [this]() {
            this->displayMenu();
        });
        session().setMenuItemPrice(newPriceMoney);
    });
}

ManagerSessionControl& ManagerPage::session() {
    return *dynamic_cast<ManagerSessionControl*>(mainWindow.getSession().value());
}
