#include "storage/customeraccount.h"

#include <QDebug>

CustomerAccount::CustomerAccount(QString name, QString username, UserId id, Money::Dollars loyaltyPoints, Money::Cents accountCredit, QString email, QString address)
    : UserAccount(id, name, username)
    , loyaltyPoints(loyaltyPoints)
    , accountCredit(accountCredit)
    , email(email)
    , address(address)
{}

Money::Dollars CustomerAccount::getLoyaltyPoints() const {
    return loyaltyPoints;
}

Money::Cents CustomerAccount::getAccountCredit() const {
    return accountCredit;
}

QString CustomerAccount::getEmail() const {
    return email;
}

QString CustomerAccount::getAddress() const {
    return address;
}

const QVector<OrderId>& CustomerAccount::getOrderHistory() const {
    return orderHistory;
}

std::optional<OrderId> CustomerAccount::getCurrentOrder() const {
    return currentOrder;
}

void CustomerAccount::useLoyaltyPoints(Money::Dollars amount) {
    loyaltyPoints -= amount;
}

void CustomerAccount::useAccountCredit(Money::Cents amount) {
    accountCredit -= amount;
}

void CustomerAccount::addLoyaltyPoints(Money::Dollars amount) {
    loyaltyPoints += amount;
}

void CustomerAccount::addAccountCredit(Money::Cents amount) {
    accountCredit += amount;
}

void CustomerAccount::setEmail(QString newEmail) {
    email = newEmail;
}

void CustomerAccount::setAddress(QString newAddress) {
    address = newAddress;
}

void CustomerAccount::setCurrentOrder(OrderId order) {
    currentOrder = order;
}

//ian: changed for bug with how once order mvoed to history hcustomer no longer has active order and can place new one
bool CustomerAccount::moveCurrentOrderToHistory()
{
    if (!currentOrder.has_value())
        return false;

    orderHistory.append(currentOrder.value());
    currentOrder.reset();

    return true;
}

void CustomerAccount::addOrderDirectlyToHistory(OrderId order) {
    orderHistory.append(order);
}
