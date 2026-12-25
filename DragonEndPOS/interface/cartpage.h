//turns out you cant name your thing "cart" because then itll be both a class name and a variable name so like i have to review and change all the naming :D  
//turns out linux case sensitive to when i did my normal camelcase i had cartPage.h and so cartpage.h was not descoverable in the .pro lkmao
#ifndef CARTPAGE_H
#define CARTPAGE_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QMap>

#include "typedefs.h"
#include "storage/menuitem.h"
#include "applicationcontrol/customersessioncontrol.h"

//YEAH NOT GONNA LIE ITS LIKE 3AM MY BRAIN IS FRIED AND THIS NAMING STUFF IS GETING ME ALL CONFUSED SO IF THERES SMTH WRONG WITHTEH CONVENTION CAN YOU CHANGE IT 
class MainWindow;
class CartPage : public QWidget
{
    Q_OBJECT

public:
    explicit CartPage(QWidget* parent = nullptr);

    void refreshCart(
        const QMap<MenuItemId, quint16>& cart
    );

signals:
    void backRequested();
    void logoutRequested();

    void increaseRequested(MenuItemId id);
    void decreaseRequested(MenuItemId id);
    void removeRequested(MenuItemId id);
    void clearRequested();

    void checkoutRequested();

private:
    MainWindow& mainWindow;
    QPushButton* backButton;
    QPushButton* logoutButton;

    QWidget* cartContainer;
    QVBoxLayout* cartLayout;

    QLabel* itemCountLabel;
    QLabel* subtotalLabel;
    QLabel* totalLabel;

    QPushButton* clearButton;
    QPushButton* checkoutButton;

    void setupUI();
    void setupConnections();

    void clearRows();

    CustomerSessionControl& session();

    void createCartRow(
        MenuItemId id,
        quint16 quantity
    );

    QString getImagePath(MenuItemId id) const;
};

#endif // CARTPAGE_H
