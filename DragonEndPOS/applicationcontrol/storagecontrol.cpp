#include "applicationcontrol/storagecontrol.h"

StorageControl::StorageControl() {}

StorageControl::~StorageControl() {}

const UserAccount& StorageControl::getUserById(UserId id) const {
    return *storage.getUsers().find(id).value();
}

std::optional<UserId> StorageControl::getUserIdByNameOrUsername(QString nameOrUsername) const {
    const QMap<UserId, UserAccount*>& users = storage.getUsers();
    for (UserId id : users.keys()) {
        if ((users[id]->getName() == nameOrUsername) || (users[id]->getUsername() == nameOrUsername)) {
            return id;
        }
    }

    return {};
}

const Order& StorageControl::getOrderById(OrderId id) const {
    return *storage.getOrders().find(id).value();
}

const OrderQueue& StorageControl::getOrderQueue() const {
    return storage.getOrderQueue();
}

const QMap<MenuItemId, MenuItem*>& StorageControl::getMenu() const {
    return storage.getMenu();
}

QVector<const Order*> StorageControl::getCompletedOrders(){
    QMap<OrderId, Order*> ordersById = storage.getOrders();
    QList<OrderId> ordersIds = ordersById.keys();

    QVector<const Order*> completedOrders;
    for (OrderId id : ordersById.keys()){
        if (ordersById[id]->getStatus() == OrderStatus::Completed ){
            completedOrders.append(ordersById[id]);
        }
    }
    return completedOrders;
}

OrderId StorageControl::submitOrder(UserId customer, const QMap<MenuItemId, quint16>& items, const Order::Numbers& numbers) {
    CustomerAccount& customerAccount = dynamic_cast<CustomerAccount&>(*storage.getUsersMut()[customer]);
    const OrderId orderId = storage.getNextAvailableOrderId();
    storage.getOrdersMut().insert(orderId, new Order(items, numbers, orderId, QDate::currentDate(), customer));
    customerAccount.setCurrentOrder(orderId);
    // The current order should not be added to the customer's order history
    storage.getOrderQueueMut().pushOrder(orderId);
    storage.writeModifications();
    return orderId;
}

void StorageControl::completeOrder(OrderId order) {
    Order& storedOrder = *storage.getOrdersMut()[order];
    storedOrder.updateStatus(OrderStatus::Completed);
    storage.getOrderQueueMut().popOrder(order);
    CustomerAccount& customer = dynamic_cast<CustomerAccount&>(*storage.getUsersMut()[storedOrder.getCustomer()]);
    customer.addLoyaltyPoints(storedOrder.getNumbers().loyaltyPointsEarned);
    storage.writeModifications();
}

void StorageControl::cancelOrder(OrderId order){
    Order& storedOrder = *storage.getOrdersMut()[order];
    storedOrder.updateStatus(OrderStatus::Cancelled);
    // More things have to also happen here
    storage.getOrderQueueMut().popOrder(order);
    CustomerAccount& customer = dynamic_cast<CustomerAccount&>(*storage.getUsersMut()[storedOrder.getCustomer()]);
    customer.moveCurrentOrderToHistory();
    customer.addAccountCredit(storedOrder.getNumbers().amountCharged);
    customer.addAccountCredit(storedOrder.getNumbers().accountCreditUsed);
    customer.useLoyaltyPoints(storedOrder.getNumbers().loyaltyPointsEarned);
    customer.addLoyaltyPoints(storedOrder.getNumbers().loyaltyPointsUsed);
    storage.writeModifications();
}

void StorageControl::pickUpOrder(OrderId order){
    Order& storedOrder = *storage.getOrdersMut()[order];
    storedOrder.updateStatus(OrderStatus::PickedUp);
    // More things have to happen here also
    storage.getOrderQueueMut().popOrder(order);
    CustomerAccount& customer = dynamic_cast<CustomerAccount&>(*storage.getUsersMut()[storedOrder.getCustomer()]);
    customer.moveCurrentOrderToHistory();
    storage.writeModifications();
}

void StorageControl::updateUserEmail(UserId id, QString newEmail) {
    CustomerAccount& customer = dynamic_cast<CustomerAccount&>(*storage.getUsersMut()[id]);
    customer.setEmail(newEmail);
    storage.writeModifications();
}

void StorageControl::updateUserAddress(UserId id, QString newAddress) {
    CustomerAccount& customer = dynamic_cast<CustomerAccount&>(*storage.getUsersMut()[id]);
    customer.setAddress(newAddress);
    storage.writeModifications();
}

void StorageControl::setMenuItemPrice(MenuItemId id, Money::Cents newPrice){
    QMap<MenuItemId, MenuItem*>& menu =  storage.getMenuMut();
    menu.value(id)->setPrice(newPrice);
    storage.writeModifications();
}
