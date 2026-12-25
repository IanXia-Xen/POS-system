#include "interface/mainwindow.h"
#include "ui_mainwindow.h"

#include "interface/administratorpage.h"
#include "interface/loginpage.h"
#include "applicationcontrol/logincontrol.h"
#include "interface/customerpage.h"
#include "storage/customeraccount.h"
#include "applicationcontrol/usersessioncontrol.h"

#include <QVBoxLayout>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setupAccountPage();
    setupOrderHistoryPage();

    //want pages to fill enter winfow and hide unnecessary stuff
    QVBoxLayout* layout = new QVBoxLayout(ui->centralwidget);

    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(ui->pages);

    ui->menubar->hide();
    ui->statusbar->hide();

    connect(&applicationControl, &ApplicationControl::loggedIn, this, &MainWindow::handleLogin);
    connect(&applicationControl, &ApplicationControl::loggedOut, this, &MainWindow::handleLogout);

    loginPage = new LoginPage(applicationControl);
    ui->pages->addWidget(loginPage);
    ui->pages->setCurrentWidget(loginPage);
}

//revamped
void MainWindow::handleLogin() {
    const UserSessionControl& session = *applicationControl.getSession().value();
    const UserAccount& user = session.getUser();

    //check if customer
    if (dynamic_cast<const CustomerAccount*>(&user) != nullptr) {
        customerPage = new CustomerPage(this);

        connect(
            customerPage, 
            &CustomerPage::logoutRequested,
            this, 
            &MainWindow::requestLogout
        );

        connect(
            customerPage, 
            &CustomerPage::accountRequested,
            this, 
            &MainWindow::showAccountPage
        );

        connect(
            customerPage, 
            &CustomerPage::historyRequested,
            this, 
            &MainWindow::showOrderHistoryPage
        );

        connect(
            customerPage, 
            &CustomerPage::completeOrderRequested,
            this, 
            &MainWindow::handleCompleteOrder
        );

        userPage = customerPage;
    } else if (dynamic_cast<const KitchenStaffAccount*>(&user) != nullptr) {
        kitchenStaffPage = new KitchenStaffPage(this);
        connect(
            kitchenStaffPage,
            &KitchenStaffPage::logoutRequested,
            this,
            &MainWindow::requestLogout
        );
        userPage = kitchenStaffPage;
    } else if (dynamic_cast<const CashierAccount*>(&user) != nullptr) {
        cashierPage = new CashierPage(this);
        connect(
            cashierPage,
            &CashierPage::logoutRequested,
            this,
            &MainWindow::requestLogout
        );
        userPage = cashierPage;
    } else if (dynamic_cast<const ManagerAccount*>(&user) != nullptr) {
        managerPage = new ManagerPage(this);
        connect(
            managerPage,
            &ManagerPage::logoutRequested,
            this,
            &MainWindow::requestLogout
        );
        userPage = managerPage;
    } else {
        administratorPage = new AdministratorPage(this);
        connect(
            administratorPage,
            &AdministratorPage::logoutRequested,
            this,
            &MainWindow::requestLogout
        );
        userPage = administratorPage;
    }

    ui->pages->addWidget(userPage);
    ui->pages->setCurrentWidget(userPage);
}

//used deleleLater incase timing issues 
//edit(s) more cleanup for new pages
void MainWindow::handleLogout()
{
    ui->pages->setCurrentWidget(loginPage);

    if (userPage != nullptr) {
        ui->pages->removeWidget(userPage);
        userPage->deleteLater();
        userPage = nullptr;
    }

    if (accountPage != nullptr) {
        accountPage->reset();
    }

    if (dashboardPage != nullptr) {
        dashboardPage->reset();
    }

    //lol turns out this is actually necessary for proper reset cause otherwise itll keep previous info
    loginPage->reset();
}

MainWindow::~MainWindow() {
    delete loginPage;
    if (userPage != nullptr) {
        delete userPage;
    }
    delete ui;
}

// Maybe there's somewhere better to put this
void MainWindow::clearLayout(QLayout* layoutObj) {
    QLayoutItem* w;
    while ((w = layoutObj->takeAt(0)) != nullptr) {
        delete w->widget();
        delete w;
    }
}

std::optional<UserSessionControl*> MainWindow::getSession() {
    return applicationControl.getSession();
}

void MainWindow::setupAccountPage()
{
    //create account page 
    accountPage = new AccountPage(this);
    ui->pages->addWidget(accountPage);

    //return to menu 
    connect(
        accountPage,
        &AccountPage::backRequested,
        this,
        &MainWindow::showCustomerPage
    );

    // THIS IS A VERY VERY VERY VERY VERY VERY BAD BAD BAD BAD BAD BAD BAD BAD BAD BAD BAD BAD BAD TEMPORARY FIX
    connect(accountPage, &AccountPage::updateAccountRequested, this, [this](const QString& email, const QString& address) {
        // WHYYYYYYYYYYYYYYYYYYYYYYYYYYYYY OH LORDS BEYON D AND ABOVE WHYYY
        CustomerSessionControl& session =
                dynamic_cast<CustomerSessionControl&>(const_cast<UserSessionControl&>(*this->applicationControl.getSession().value()));
        ChangeDetailsControl& changeDetailsControl = session.prepareChangeDetailsControl();
        connect(&changeDetailsControl, &ChangeDetailsControl::success, accountPage, &AccountPage::handleUpdateSuccess);
        session.changeDetails(email, address);
    });

    //logout
    connect(
        accountPage,
        &AccountPage::logoutRequested,
        this,
        &MainWindow::requestLogout
    );
}

void MainWindow::showAccountPage()
{
    //get current session for logged in user
    auto session = applicationControl.getSession();
    if (!session.has_value())
        return;

    const UserAccount& user =
        session.value()->getUser();

    //make sure its a customer then load their info
    const CustomerAccount* customer =
        dynamic_cast<const CustomerAccount*>(&user);

    if (customer == nullptr)
        return;

    accountPage->loadAccount(*customer);
    ui->pages->setCurrentWidget(accountPage);
}

void MainWindow::showCustomerPage()
{
    if (customerPage != nullptr)
    {
        ui->pages->setCurrentWidget(customerPage);
    }
}

void MainWindow::requestLogout()
{
    if (!applicationControl.getSession().has_value())
        return;

    applicationControl.prepareLogoutControl();

    applicationControl.logout();
}

void MainWindow::setupOrderHistoryPage()
{
    dashboardPage = new CustomerDash(this);
    ui->pages->addWidget(dashboardPage);

    connect(
        dashboardPage,
        &CustomerDash::backRequested,
        this, 
        &MainWindow::showCustomerPage
    );

    connect(
        dashboardPage,
        &CustomerDash::accountRequested,
        this, 
        &MainWindow::showAccountPage);

    connect(
        dashboardPage,
        &CustomerDash::logoutRequested,
        this, 
        &MainWindow::requestLogout
    );

    connect(dashboardPage, &CustomerDash::cancelOrderRequested, this, [this]() {
        CustomerSessionControl& session =
                dynamic_cast<CustomerSessionControl&>(const_cast<UserSessionControl&>(*this->applicationControl.getSession().value()));
        // not even handling the success/failure cases because really who cares atp
        (void)session.prepareCancelOrderControl();
        session.cancelOrder();
    });

    connect(
        accountPage,
        &AccountPage::historyRequested,
        this, 
        &MainWindow::showOrderHistoryPage
    );
}

void MainWindow::showOrderHistoryPage()
{
    auto session = applicationControl.getSession();
    if (!session.has_value())
        return;

    const auto* customerSession = dynamic_cast<const CustomerSessionControl*>(session.value());

    if (customerSession == nullptr)
    {
        QMessageBox::warning(
            this,
            "Order History",
            "Sorry bub custoemr session unavailable!"
        );

        return;
    }

    dashboardPage->loadDashboard(*customerSession);
    ui->pages->setCurrentWidget(dashboardPage);
}

void MainWindow::handleCompleteOrder(
    Money::Dollars loyaltyPoints,
    Money::Cents accountCredit)
{
    CustomerSessionControl* session = dynamic_cast<CustomerSessionControl*>(getSession().value());

    if (!session || !customerPage)
        return;

    //no empty orders
    const auto& cart = customerPage->getCart();
    if (cart.isEmpty())
    {
        customerPage->handleOrderFailure("Sorry bud your cart is empty!");
        return;
    }

    //cant have multiple in progress orders
    if (session->getCustomer().getCurrentOrder().has_value())
    {
        customerPage->handleOrderFailure("Sorry bud you already have a order in progress!");
        return;
    }

    //backend validation
    PlaceOnlineOrderControl& control = session->preparePlaceOnlineOrderControl();
    bool failed = false;
    bool success = false;

    connect(
        &control, 
        &PlaceOnlineOrderControl::failure,
        this, 
        [&](PlaceOnlineOrderControl::FailureReason reason)
        {
            Q_UNUSED(reason);
            failed = true;
        });

    connect(
        &control, 
        &PlaceOnlineOrderControl::success,
        this, 
        [&](OrderId id)
        {
            Q_UNUSED(id);
            success = true;
        });

    //trasver all to backend 
    for (auto it = cart.cbegin(); it != cart.cend(); ++it)
    {
        for (int i = 0; i < it.value(); i++)
        {
            control.addItemToOrder(it.key());
        }
    }

    //payment info
    control.setLoyaltyPointsForOrder(loyaltyPoints);
    if (!failed)
        control.setAccountCreditForOrder(accountCredit);

    if (failed)
    {
        session->cancelPlaceOnlineOrder();
        customerPage->handleOrderFailure("Sorry bud invalid loyalty points or account credit!");
        return;
    }
    
    //actually place the order
    session->placeOnlineOrder();
    if (!success)
    {
        customerPage->handleOrderFailure("Sorry bud unable to place order");
        return;
    }

    customerPage->handleOrderSuccess();
    QMessageBox::information(
        this,
        "Order Placed",
        "Nice bud your order has been placed successfully!"
    );

    showOrderHistoryPage();
}
