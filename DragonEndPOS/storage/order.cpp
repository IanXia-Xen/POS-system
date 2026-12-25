#include "storage/order.h"

#include "storage/customeraccount.h"

Order::Order(QMap<MenuItemId, quint16> items, const Numbers& numbers, OrderId id, QDate datePurchased, UserId customer)
    : items(items)
    , numbers(numbers)
    , id(id)
    , datePurchased(datePurchased)
    , customer(customer)
{}

OrderStatus Order::updateStatus(OrderStatus newStatus) {
    OrderStatus oldStatus = status;
    status = newStatus;
    return oldStatus;
}

UserId Order::getCustomer() const {
    return customer;
}

OrderId Order::getId() const {
    return id;
}

const Order::Numbers& Order::getNumbers() const {
    return numbers;
}

const QMap<MenuItemId, quint16>& Order::getItems() const {
    return items;
}

OrderStatus Order::getStatus() const {
    return status;
}

QDate Order::getDatePurchased() const {
    return datePurchased;
}

Order::Numbers Order::computeNumbers(Money::Cents price, Money::Dollars loyaltyPointsUsed, Money::Cents accountCreditUsed) {
    
    //ian: added {} to avoid undef while testing
    Numbers numbers{};
    numbers.price = price;
    numbers.loyaltyPointsUsed = loyaltyPointsUsed;
    numbers.accountCreditUsed = accountCreditUsed;


    numbers.tax = numbers.price * 0.15;
    numbers.finalPrice = numbers.price + numbers.tax;

    Money::Cents reductionCounter = numbers.price;
    reductionCounter -= Money::toCents(numbers.loyaltyPointsUsed);
    reductionCounter -= numbers.accountCreditUsed;

    if (numbers.loyaltyPointsUsed == 0) {
        numbers.loyaltyPointsEarned = Money::toDollarsRoundedDown(numbers.finalPrice) / 3;
    }
    numbers.amountCharged = reductionCounter + numbers.tax;

    return numbers;
}
