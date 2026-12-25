#ifndef CUSTOMERPAGE_H
#define CUSTOMERPAGE_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QGridLayout>
#include <QMap>
#include <optional>
#include <QStackedWidget>

#include "typedefs.h"
#include "storage/menuitem.h"
#include "applicationcontrol/customersessioncontrol.h"

class CartPage;
class MainWindow;
class CheckoutPage;
class UserSessionControl;
class CustomerPage : public QWidget
{
    Q_OBJECT

public:
    explicit CustomerPage(QWidget* parent = nullptr);

    //cart stuff
    const QMap<MenuItemId, quint16>& getCart() const;
    Money::Cents getSubtotal();

    //checkout stuff
    void handleOrderSuccess();
    void handleOrderFailure(const QString& message);

signals:
    void addItemRequested(MenuItemId id);
    void logoutRequested();
    void cartRequested();
    void checkoutRequested();
    void accountRequested();
    void historyRequested();

    //checkout stuff
    void completeOrderRequested(
        Money::Dollars loyaltyPoints,
        Money::Cents accountCredit
    );

private slots:
    //cat filtering
    void showAllItems();
    void showSandwiches();
    void showHotBeverages();
    void showColdBeverages();

    //cart stuff
    void addToCart(MenuItemId id);
    void decreaseQuantity(MenuItemId id);
    void removeFromCart(MenuItemId id);
    void clearCart();

    //page stuff
    void showCart();
    void showMenu();

    //checkout stuff
    void showCheckout();
    void returnFromCheckout();

private:
    QMap<MenuItemId, quint16> cart;

    MainWindow& mainWindow;

    QPushButton* allButton;
    QPushButton* sandwichButton;
    QPushButton* hotBeverageButton;
    QPushButton* coldBeverageButton;

    QPushButton* accountButton;
    QPushButton* historyButton;
    QPushButton* logoutButton;

    QLabel* categoryLabel;
    QWidget* menuContainer;
    QGridLayout* menuGridLayout;

    QLabel* totalLabel;
    QPushButton* cartButton;
    QPushButton* checkoutButton;

    //cart.h/cpp stuff
    QStackedWidget* customerPages;
    QWidget* menuPage;
    CartPage* cartPage;

    //checkout stuff
    CheckoutPage* checkoutPage;
    QWidget* previousPage = nullptr;

    void setupUI();
    void setupConnections();
    void clearMenu();
    void updateCartSummary();

    CustomerSessionControl& session();

    void displayMenu(
        std::optional<MenuCategory> category
        = std::nullopt
    );
};

#endif // CUSTOMERPAGE_H
