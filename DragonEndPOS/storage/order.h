#ifndef ORDER_H
#define ORDER_H


#include <QMap>
#include <QDate>
#include <QVector>

#include "storage/menuitem.h"
#include "typedefs.h"

class CustomerAccount;

class Order {
public:
    struct Numbers {
        // initial price of the order
        Money::Cents price;
        // tax on the price of the order
        Money::Cents tax;
        // price + tax
        Money::Cents finalPrice;
        // number of loyalty points applied to the order
        Money::Dollars loyaltyPointsUsed;
        // number of loyalty points earned AFTER the order is placed
        Money::Dollars loyaltyPointsEarned;
        // number of account credits applied to the order
        Money::Cents accountCreditUsed;
        // actual amount charged to customer after reductions
        Money::Cents amountCharged;
    };

    explicit Order(QMap<MenuItemId, quint16> items, const Numbers& numbers, OrderId id, QDate datePurchased, UserId customer);
    const QMap<MenuItemId, quint16>& getItems() const;
    OrderStatus getStatus() const;
    OrderId getId() const;
    QDate getDatePurchased() const;
    UserId getCustomer() const;
    const Numbers& getNumbers() const;

    OrderStatus updateStatus(OrderStatus newStatus);

    static Numbers computeNumbers(Money::Cents price, Money::Dollars loyaltyPointsUsed, Money::Cents accountCreditUsed);
private:
    OrderStatus status = OrderStatus::InProgress;
    
    // Unfortunately has to be a pointer because it's a hash map key
    const QMap<MenuItemId, quint16> items;
    const Numbers numbers;
    const OrderId id;
    const QDate datePurchased;
    const UserId customer;
};

#endif // ORDER_H
