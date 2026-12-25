#ifndef CUSTOMERACCOUNT_H
#define CUSTOMERACCOUNT_H

#include <optional>
#include <functional>

#include "storage/order.h"
#include "storage/useraccount.h"

class CustomerAccount : public UserAccount {
public:
    CustomerAccount(QString name, QString username, UserId accountId, Money::Dollars loyaltyPoints, Money::Cents accountCredit, QString email, QString address);
    int getAccountNumber() const;
    Money::Dollars getLoyaltyPoints() const;
    Money::Cents getAccountCredit() const;
    QString getEmail() const;
    QString getAddress() const;
    const QVector<OrderId>& getOrderHistory() const;
    std::optional<OrderId> getCurrentOrder() const;

    void useLoyaltyPoints(Money::Dollars amount);
    void useAccountCredit(Money::Cents amount);

    void addLoyaltyPoints(Money::Dollars amount);
    void addAccountCredit(Money::Cents amount);

    void setEmail(QString email);
    void setAddress(QString address);

    void setCurrentOrder(OrderId order);
    bool moveCurrentOrderToHistory();

    void addOrderDirectlyToHistory(OrderId order);

private:
    Money::Dollars loyaltyPoints;
    Money::Cents accountCredit;
    QString email;
    QString address;

    QVector<OrderId> orderHistory;
    std::optional<OrderId> currentOrder;
};

#endif // CUSTOMERACCOUNT_H
