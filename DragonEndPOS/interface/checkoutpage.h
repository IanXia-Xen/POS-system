//idk i thought itd be easier to split this from the cart and stuff plus this is how it normally is on the apps
#ifndef CHECKOUTPAGE_H
#define CHECKOUTPAGE_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QMap>

#include "typedefs.h"
#include "storage/menuitem.h"
#include "storage/order.h"
#include "applicationcontrol/customersessioncontrol.h"

class MainWindow;
class CheckoutPage : public QWidget
{
    Q_OBJECT

public:
    explicit CheckoutPage(QWidget* parent = nullptr);

    void refreshCheckout(
        const QMap<MenuItemId, quint16>& cart,
        Money::Dollars loyaltyPoints,
        Money::Cents accountCredit
    );

    void showError(const QString& message);

signals:
    void backRequested();
    void logoutRequested();

    void confirmRequested(
        Money::Dollars loyaltyPoints,
        Money::Cents accountCredit
    );

private:
    Money::Dollars availableLoyalty = 0;
    Money::Cents availableCredit = 0;

    Money::Cents subtotal = 0;

    bool hasItems = false;
    bool paymentValid = false;

    Money::Dollars loyaltyUsed = 0;
    Money::Cents creditUsed = 0;

    MainWindow& mainWindow;

    QPushButton* backButton;
    QPushButton* logoutButton;

    QVBoxLayout* orderLayout;

    QLabel* loyaltyBalanceLabel;
    QLabel* creditBalanceLabel;

    QLineEdit* loyaltyInput;
    QLineEdit* creditInput;

    QLabel* subtotalLabel;
    QLabel* taxLabel;
    QLabel* loyaltyDiscountLabel;
    QLabel* creditUsedLabel;
    QLabel* amountDueLabel;
    QLabel* loyaltyEarnedLabel;

    QLabel* errorLabel;
    QPushButton* confirmButton;

    void setupUI();
    void setupConnections();
    void clearOrderDetails();
    void updatePaymentSummary();

    bool validatePayment();

    CustomerSessionControl& session();
};

#endif // CHECKOUTPAGE_H
