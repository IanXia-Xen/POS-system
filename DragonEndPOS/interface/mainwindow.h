#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include "interface/AdministratorPage.h"
#include "interface/loginpage.h"
#include "applicationcontrol/applicationcontrol.h"
#include "interface/accountpage.h"
#include "interface/customerpage.h"
#include "interface/customerdash.h"
#include "applicationcontrol/customersessioncontrol.h"
#include "interface/kitchenstaffpage.h"
#include "interface/cashierpage.h"
#include "interface/managerpage.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    // Maybe there's somewhere better to put this
    static void clearLayout(QLayout* layoutObj);

    void handleLogin();
    void handleLogout();

    std::optional<UserSessionControl*> getSession();

private:
    Ui::MainWindow *ui;

    // qt prefers pointers here
    //changed pointer type to allow holding customerpage and userpage
    LoginPage* loginPage;
    QWidget* userPage = nullptr;

    ApplicationControl applicationControl;

    //accoutnpage stuff 
    AccountPage* accountPage = nullptr;
    CustomerDash* dashboardPage = nullptr;
    CustomerPage* customerPage = nullptr;
    KitchenStaffPage* kitchenStaffPage = nullptr;
    CashierPage* cashierPage = nullptr;
    ManagerPage* managerPage = nullptr;
    AdministratorPage* administratorPage = nullptr;


    void setupAccountPage();
    void showAccountPage();
    void showCustomerPage();
    void requestLogout();

    void setupOrderHistoryPage();
    void showOrderHistoryPage();

    //checkout stuff
    void handleCompleteOrder(
        Money::Dollars loyaltyPoints,
        Money::Cents accountCredit
    );
};
#endif // MAINWINDOW_H
