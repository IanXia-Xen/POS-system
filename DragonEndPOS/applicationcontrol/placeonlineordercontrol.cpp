#include "applicationcontrol/placeonlineordercontrol.h"

#include <QDebug>

#include "storage/order.h"
#include "storage/customeraccount.h"

PlaceOnlineOrderControl::PlaceOnlineOrderControl(StorageControl& storage, UserId customer, QObject* parent)
    : QObject(parent)
    , storage(storage)
    , customer(customer)
{}

PlaceOnlineOrderControl::TemporaryOrderView PlaceOnlineOrderControl::getCurrentOrder() {
    TemporaryOrderView orderView;
    const QMap<MenuItemId, MenuItem*>& menu = storage.getMenu();
    for (MenuItemId itemId : items.keys()) {
        orderView.items.append({
            *menu[itemId],
            items[itemId]
        });
    }
    return orderView;
}

void PlaceOnlineOrderControl::addItemToOrder(MenuItemId item) {
    if (!items.contains(item)) {
        items[item] = 1;
    } else {
        items[item] += 1;
    }

    recalculateOrderNumbers();
}

void PlaceOnlineOrderControl::removeItemFromOrder(MenuItemId item) {
    if (!items.contains(item)) {
        return;
    } else {
        items[item] -= 1;
        if (items[item] == 0) {
            items.remove(item);
        }
    }

    recalculateOrderNumbers();
}

//ian: bug with how new amounts never asasigned before recalc
//ALSO I HAVE NEVER BEEN A BIGGER HATER OF WIDE CODE LMAO 
//get changed >:)
void PlaceOnlineOrderControl::setLoyaltyPointsForOrder(
    Money::Dollars loyaltyPoints
) 
{
    //cant redeem more than half 
    if (loyaltyPoints >
        Money::toDollarsRoundedDown(numbers.price / 2))
    {
        emit failure(FailureReason::TooManyLoyaltyPoints);
        return;
    }

    const CustomerAccount& customerAccount =
        dynamic_cast<const CustomerAccount&>(
            storage.getUserById(customer)
        );

    //check balances and combined discounts
    if (loyaltyPoints > customerAccount.getLoyaltyPoints())
    {
        emit failure(FailureReason::NotEnoughLoyaltyPoints);
        return;
    }

    Money::Cents remainingSubtotal =
        numbers.price - Money::toCents(loyaltyPoints);

    if (numbers.accountCreditUsed > remainingSubtotal)
    {
        emit failure(FailureReason::NegativeAmountCharged);
        return;
    }

    numbers.loyaltyPointsUsed = loyaltyPoints;
    recalculateOrderNumbers();
}

//ian: same thing here 
//FUCK WIDE CODE 
//this and the loyalty change should fix the unsigned comparison thing i get while building previous iterations 
void PlaceOnlineOrderControl::setAccountCreditForOrder(
    Money::Cents accountCredit
)
{
    const CustomerAccount& customerAccount =
        dynamic_cast<const CustomerAccount&>(
            storage.getUserById(customer)
        );

    //check balances and combined discounts
    if (accountCredit > customerAccount.getAccountCredit())
    {
        emit failure(FailureReason::NotEnoughAccountCredit);
        return;
    }

    Money::Cents remainingSubtotal =
        numbers.price -
        Money::toCents(numbers.loyaltyPointsUsed);

    //cant exceed total 
    if (accountCredit > remainingSubtotal)
    {
        emit failure(FailureReason::NegativeAmountCharged);
        return;
    }

    numbers.accountCreditUsed = accountCredit;
    recalculateOrderNumbers();
}

void PlaceOnlineOrderControl::submitOrder() {
    OrderId createdOrder = storage.submitOrder(customer, items, numbers);
    emit success(createdOrder);
}

void PlaceOnlineOrderControl::recalculateOrderNumbers() {
    const QMap<MenuItemId, MenuItem*>& menu = storage.getMenu();
    numbers.price = 0;
    for (MenuItemId item : items.keys()) {
        numbers.price += menu[item]->getPrice() * items[item];
    }

    numbers = Order::computeNumbers(numbers.price, numbers.loyaltyPointsUsed, numbers.accountCreditUsed);
}
