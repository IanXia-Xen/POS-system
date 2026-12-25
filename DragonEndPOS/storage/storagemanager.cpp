#include "storage/storagemanager.h"

#include <QTime>
#include <QRandomGenerator>



QMap<UserId, UserAccount*> constructDummyUsers() {
    QMap<UserId, UserAccount*> users;
    UserId currentUserId = 1000;
    users.insert(currentUserId, (UserAccount*)(new CustomerAccount("Michael", "iammichael", currentUserId, 0, 0, "michaelkloosterman@cmail.carleton.ca", "lennox1049")));
    ++currentUserId;
    users.insert(currentUserId, (UserAccount*)(new CustomerAccount("eric", "dontdoxme", currentUserId, 0, 0, "eric@realmail.ca", "realhouse1")));
    ++currentUserId;
    users.insert(currentUserId, (UserAccount*)(new CustomerAccount("vonas", "indiana_vones", currentUserId, 0, 0, "vonas@realmail.ca", "cordinsea9401")));
    ++currentUserId;
    users.insert(currentUserId, (UserAccount*)(new CustomerAccount("Mr moneybags", "moneybagsmcgee", currentUserId, 0, 0, "ilovemoney@rich.money", "bighouse1")));
    ++currentUserId;
    users.insert(currentUserId, (UserAccount*)(new CustomerAccount("timmy", "little timmy", currentUserId, 0, 0, "tims_mom@united.parents.ca", "familyhome1")));
    ++currentUserId;
    users.insert(currentUserId, (UserAccount*)(new KitchenStaffAccount(currentUserId, "Gorden", "chef Gorden")));
    ++currentUserId;
    users.insert(currentUserId, (UserAccount*)(new KitchenStaffAccount(currentUserId, "remmy", "notarat4")));
    ++currentUserId;
    users.insert(currentUserId, (UserAccount*)(new CashierAccount(currentUserId, "beaveson", "onemmoreday")));
    ++currentUserId;
    users.insert(currentUserId, (UserAccount*)(new CashierAccount(currentUserId, "Zeus", "God of thunder")));
    ++currentUserId;
    users.insert(currentUserId, (UserAccount*)(new ManagerAccount(currentUserId, "sam altman", "Destroyer of worlds")));
    ++currentUserId;
    users.insert(currentUserId, (UserAccount*)(new AdministratorAccount(currentUserId, "harold the hare", "num1racer")));
    return users;
}

void StorageManager::writeModifications(){
    saveOrders();
    saveMenuItems();
    saveUsers();
    saveIncompleteOrders();
}


void StorageManager::saveUsers(){
    //db
    //db.transaction();
    //usersById
    QSqlQuery query(db);
    const QStringList Statements = {
            "CREATE TABLE IF NOT EXISTS users ("
            "id INTEGER PRIMARY KEY, usertype TEXT NOT NULL, "
            "name TEXT NOT NULL, username TEXT NOT NULL);",
            "CREATE TABLE IF NOT EXISTS customers ("
            "id INTEGER PRIMARY KEY, name TEXT NOT NULL, username TEXT NOT NULL, "
            "loyalty_points INTEGER NOT NULL, account_credit INTEGER NOT NULL, "
            "email TEXT NOT NULL, address TEXT NOT NULL, "
            "FOREIGN KEY (id) REFERENCES users(id));"
        };
    for(const QString& statement : Statements){
        //qDebug() << statement << ": got execed";
        if(!query.exec(statement)){
            qDebug() << query.lastError().text();
            //error = query.lastError().text();
            db.rollback();
        }
    }


    QSqlQuery userInsert(db);
        userInsert.prepare(
        "INSERT OR REPLACE INTO users"
        "(id, usertype, name, username) "
        "VALUES (:id, :usertype, :name, :username)"
    );
    QSqlQuery customerInsert(db);
    customerInsert.prepare(
        "INSERT OR REPLACE INTO customers "
        "(id, name, username, loyalty_points, account_credit, email, address) "
        "VALUES (:id, :name, :username, :loyalty_points, :account_credit, :email, :address)"
    );
    QList<UserId> userIds = usersById.keys();

    for(int i = 0; i < usersById.size(); i++ ){
        UserAccount* user = usersById.value(userIds.at(i));
        //userInsert(db);
        QString usertype;

        if(dynamic_cast<CustomerAccount*>(user) != nullptr){
            //is a customer user
            CustomerAccount* customer = dynamic_cast<CustomerAccount*>(user);
            usertype = "customer";

           customerInsert.bindValue(":id",userIds.at(i));
           customerInsert.bindValue(":name",user->getName());
           customerInsert.bindValue(":username",user->getUsername());

           customerInsert.bindValue(":loyalty_points",customer->getLoyaltyPoints());
           customerInsert.bindValue(":account_credit",customer->getAccountCredit());
           customerInsert.bindValue(":email",customer->getEmail());
           customerInsert.bindValue(":address",customer->getAddress());
           customerInsert.exec();

        }else if(dynamic_cast<KitchenStaffAccount*>(user) != nullptr){
            usertype = "kitchenstaff";
            //qDebug() << "this person is kitchenstaff";
        }else if(dynamic_cast<CashierAccount*>(user) != nullptr){
            usertype = "cashier";
            //qDebug() << "this person is cashier";
        }else if(dynamic_cast<ManagerAccount*>(user) != nullptr){
            usertype = "manager";
            //qDebug() << "this person is manager";
        }else if(dynamic_cast<AdministratorAccount*>(user) != nullptr){
            usertype = "admin";
            //qDebug() << "this person is admin"  ;

        }else{
            //there is a wrong or new user type
            qDebug() << "this person simply cannot exist" ;
            usertype = "ERROR";
        }
//        qDebug() << "is the program this far??" ;

        userInsert.bindValue(":id",userIds.at(i));
        userInsert.bindValue(":usertype",usertype);
        userInsert.bindValue(":name",user->getName());
        userInsert.bindValue(":username",user->getUsername());
        userInsert.exec();
    }// all du user

}

void StorageManager::saveMenuItems() {
    QSqlQuery query(db);
    if (!query.exec(
            "CREATE TABLE IF NOT EXISTS menu_items ("
            "id INTEGER PRIMARY KEY, name TEXT NOT NULL, "
            "category INTEGER NOT NULL, price INTEGER NOT NULL)")) {
        qDebug() << "Could not create menu_items table:" << query.lastError().text();
        return;
    }

    if (!query.exec(
            "CREATE TABLE IF NOT EXISTS menu_item_ingredients ("
            "menu_item_id INTEGER NOT NULL, ingredient_type INTEGER NOT NULL, "
            "quantity REAL NOT NULL, "
            "PRIMARY KEY (menu_item_id, ingredient_type), "
            "FOREIGN KEY (menu_item_id) REFERENCES menu_items(id))")) {
        qDebug() << "Could not create menu_item_ingredients table:" << query.lastError().text();
        return;
    }

    if (!db.transaction()) {
        qDebug() << "Could not start menu item save transaction:" << db.lastError().text();
        return;
    }

    QSqlQuery menuInsert(db);
    if (!menuInsert.prepare(
            "INSERT OR REPLACE INTO menu_items (id, name, category, price) "
            "VALUES (:id, :name, :category, :price)")) {
        qDebug() << "Could not prepare menu item insert:" << menuInsert.lastError().text();
        db.rollback();
        return;
    }

    QSqlQuery ingredientDelete(db);
    if (!ingredientDelete.prepare(
            "DELETE FROM menu_item_ingredients WHERE menu_item_id = :menu_item_id")) {
        qDebug() << "Could not prepare menu ingredient delete:" << ingredientDelete.lastError().text();
        db.rollback();
        return;
    }

    QSqlQuery ingredientInsert(db);
    if (!ingredientInsert.prepare(
            "INSERT INTO menu_item_ingredients "
            "(menu_item_id, ingredient_type, quantity) "
            "VALUES (:menu_item_id, :ingredient_type, :quantity)")) {
        qDebug() << "Could not prepare menu ingredient insert:" << ingredientInsert.lastError().text();
        db.rollback();
        return;
    }

    for (const MenuItem* item : menuItemsById) {
        ingredientDelete.bindValue(":menu_item_id", item->getId());
        if (!ingredientDelete.exec()) {
            qDebug() << "Could not clear menu item ingredients:" << ingredientDelete.lastError().text();
            db.rollback();
            return;
        }

        menuInsert.bindValue(":id", item->getId());
        menuInsert.bindValue(":name", item->getName());
        menuInsert.bindValue(":category", static_cast<int>(item->getCategory()));
        menuInsert.bindValue(":price", item->getPrice());
        if (!menuInsert.exec()) {
            qDebug() << "Could not save menu item:" << menuInsert.lastError().text();
            db.rollback();
            return;
        }

        const auto& ingredients = item->getIngredients();
        for (auto ingredient = ingredients.cbegin(); ingredient != ingredients.cend(); ++ingredient) {
            ingredientInsert.bindValue(":menu_item_id", item->getId());
            ingredientInsert.bindValue(":ingredient_type", static_cast<int>(ingredient.key()));
            ingredientInsert.bindValue(":quantity", ingredient.value());
            if (!ingredientInsert.exec()) {
                qDebug() << "Could not save menu item ingredient:" << ingredientInsert.lastError().text();
                db.rollback();
                return;
            }
        }
    }

    if (!db.commit()) {
        qDebug() << "Could not commit menu item save:" << db.lastError().text();
        db.rollback();
    }
}

void StorageManager::saveOrders(){
    QSqlQuery query(db);
    query.exec(
        "CREATE TABLE IF NOT EXISTS orders ("
        "id INTEGER PRIMARY KEY, status INTEGER NOT NULL, "
        "customer_id INTEGER NOT NULL, date_purchased TEXT NOT NULL, "
        "price INTEGER NOT NULL, tax INTEGER NOT NULL, "
        "final_price INTEGER NOT NULL, loyalty_points_used INTEGER NOT NULL, "
        "loyalty_points_earned INTEGER NOT NULL, "
        "account_credit_used INTEGER NOT NULL, amount_charged INTEGER NOT NULL)"
    );


    query.exec(
                "CREATE TABLE IF NOT EXISTS order_items ("
                "order_id INTEGER NOT NULL, menu_item_id INTEGER NOT NULL, "
                "quantity INTEGER NOT NULL, "
                "PRIMARY KEY (order_id, menu_item_id), "
                "FOREIGN KEY (order_id) REFERENCES orders(id))"
                );
    if(!db.transaction()){
        qDebug() <<  "error making both tables";
        return;
    }


    QSqlQuery orderInsert(db);
    orderInsert.prepare(
       "INSERT OR REPLACE INTO orders"
        "(id, status, customer_id, date_purchased, price, tax, final_price, "
        "loyalty_points_used, loyalty_points_earned, account_credit_used, amount_charged) "
        "VALUES (:id, :status, :customer_id, :date, :price, :tax, :final_price, "
        ":points_used, :points_earned, :credit_used, :charged)"
    );
    QSqlQuery itemInsert(db);
    itemInsert.prepare(
        "INSERT OR REPLACE INTO order_items (order_id, menu_item_id, quantity) "
        "VALUES (:order_id, :menu_item_id, :quantity)"
    );

    for (const Order* order : ordersById) {
            // don't save incomplete orders
            if (!((order->getStatus() == OrderStatus::Cancelled) || (order->getStatus() == OrderStatus::PickedUp))) {
                continue;
            }
            const Order::Numbers& numbers = order->getNumbers();

            orderInsert.bindValue(":id", order->getId());
            //qDebug() << "order->getId()" << order->getId();
            orderInsert.bindValue(":status", static_cast<int>(order->getStatus()));
            orderInsert.bindValue(":customer_id", order->getCustomer());
            orderInsert.bindValue(":date", order->getDatePurchased().toString(Qt::ISODate));
            orderInsert.bindValue(":price", numbers.price);
            orderInsert.bindValue(":tax", numbers.tax);
            orderInsert.bindValue(":final_price", numbers.finalPrice);
            orderInsert.bindValue(":points_used", numbers.loyaltyPointsUsed);
            orderInsert.bindValue(":points_earned", numbers.loyaltyPointsEarned);
            orderInsert.bindValue(":credit_used", numbers.accountCreditUsed);
            orderInsert.bindValue(":charged", numbers.amountCharged);

            if (!orderInsert.exec()) {
                qDebug() << "Could not save order:" << orderInsert.lastError().text();
                db.rollback();
                return;
            }

            for (auto item = order->getItems().cbegin(); item != order->getItems().cend(); ++item) {
                itemInsert.bindValue(":order_id", order->getId());
                itemInsert.bindValue(":menu_item_id", item.key());
                itemInsert.bindValue(":quantity", item.value());
                if (!itemInsert.exec()) {
                    qDebug() << "Could not save order item:" << itemInsert.lastError().text();
                    db.rollback();
                    return;
                }
            }
        }
    db.commit();
//     qDebug() << "does this get run?" ;
}

void StorageManager::saveIncompleteOrders() {
    QSqlQuery query(db);
    if (!query.exec(
            "CREATE TABLE IF NOT EXISTS incomplete_orders ("
            "queue_position INTEGER PRIMARY KEY, order_id INTEGER NOT NULL, "
            "FOREIGN KEY (order_id) REFERENCES orders(id))")) {
        qDebug() << "Could not create incomplete_orders table:" << query.lastError().text();
        return;
    }

    if (!db.transaction()) {
        qDebug() << "Could not start incomplete order save transaction:" << db.lastError().text();
        return;
    }

    if (!query.exec("DELETE FROM incomplete_orders")) {
        qDebug() << "Could not clear incomplete_orders table:" << query.lastError().text();
        db.rollback();
        return;
    }

    QSqlQuery insertQuery(db);
    if (!insertQuery.prepare(
            "INSERT INTO incomplete_orders (queue_position, order_id) "
            "VALUES (:queue_position, :order_id)")) {
        qDebug() << "Could not prepare incomplete order insert:" << insertQuery.lastError().text();
        db.rollback();
        return;
    }

    const QVector<OrderId>& orderIds = incompleteOrders.inspect();
    for (int position = 0; position < orderIds.size(); ++position) {
        insertQuery.bindValue(":queue_position", position);
        insertQuery.bindValue(":order_id", orderIds.at(position));
        if (!insertQuery.exec()) {
            qDebug() << "Could not save incomplete order:" << insertQuery.lastError().text();
            db.rollback();
            return;
        }
    }

    if (!db.commit()) {
        qDebug() << "Could not commit incomplete order save:" << db.lastError().text();
        db.rollback();
    }
}


QMap<UserId, UserAccount*> StorageManager::loadUsers(){
    QMap<UserId, UserAccount*> users;
    QSqlQuery query(db);
    if (!query.exec(
            "SELECT users.id, users.usertype, users.name, users.username, "
            "customers.loyalty_points, customers.account_credit, "
            "customers.email, customers.address "
            "FROM users LEFT JOIN customers ON users.id = customers.id "
            "ORDER BY users.id")) {
        qDebug() << "Could not load users:" << query.lastError().text();
        return users;
    }

    while (query.next()) {
        const UserId id = query.value(0).toULongLong();
        const QString usertype = query.value(1).toString();
        const QString name = query.value(2).toString();
        const QString username = query.value(3).toString();

        if (usertype == "customer") {
            if (query.value(4).isNull()) {
                qDebug() << "Customer is missing customer details in the database:" << id;
                continue;
            }
            users.insert(id, new CustomerAccount(
                name, username, id, query.value(4).toULongLong(),
                query.value(5).toULongLong(), query.value(6).toString(),
                query.value(7).toString()));
        } else if (usertype == "kitchenstaff") {
            users.insert(id, new KitchenStaffAccount(id, name, username));
        } else if (usertype == "cashier" || usertype == "Cashier") {
            users.insert(id, new CashierAccount(id, name, username));
        } else if (usertype == "manager") {
            users.insert(id, new ManagerAccount(id, name, username));
        } else if (usertype == "admin") {
            users.insert(id, new AdministratorAccount(id, name, username));
        } else {
            qDebug() << "Skipping user with unrecognized type:" << usertype << "id:" << id;
        }
    }

    if (query.lastError().isValid()) {
        qDebug() << "Error while reading users:" << query.lastError().text();
    }
    return users;
}

OrderQueue StorageManager::loadIncompleteOrders() {
    OrderQueue queue;
    QSqlQuery query(db);
    if (!query.exec(
            "SELECT order_id FROM incomplete_orders "
            "ORDER BY queue_position DESC")) {
        qDebug() << "Could not load incomplete orders:" << query.lastError().text();
        return queue;
    }

    while (query.next()) {
        queue.pushOrder(query.value(0).toULongLong());
    }

    if (query.lastError().isValid()) {
        qDebug() << "Error while reading incomplete orders:" << query.lastError().text();
    }
    return queue;
}

QMap<MenuItemId, MenuItem*> StorageManager::loadMenuItems() {
    struct MenuItemRecord {
        QString name;
        MenuCategory category;
        Money::Cents price;
        QMap<IngredientType, double> ingredients;
    };

    QMap<MenuItemId, MenuItem*> menuItems;
    QMap<MenuItemId, MenuItemRecord> records;

    QSqlQuery menuQuery(db);
    if (!menuQuery.exec(
            "SELECT id, name, category, price FROM menu_items ORDER BY id")) {
        qDebug() << "Could not load menu items:" << menuQuery.lastError().text();
        return menuItems;
    }

    while (menuQuery.next()) {
        const MenuItemId id = menuQuery.value(0).toULongLong();
        MenuItemRecord record;
        record.name = menuQuery.value(1).toString();
        record.category = static_cast<MenuCategory>(menuQuery.value(2).toInt());
        record.price = menuQuery.value(3).toULongLong();
        records.insert(id, record);
    }

    QSqlQuery ingredientQuery(db);
    if (!ingredientQuery.exec(
            "SELECT menu_item_id, ingredient_type, quantity "
            "FROM menu_item_ingredients ORDER BY menu_item_id, ingredient_type")) {
        qDebug() << "Could not load menu item ingredients:" << ingredientQuery.lastError().text();
        return menuItems;
    }

    while (ingredientQuery.next()) {
        const MenuItemId id = ingredientQuery.value(0).toULongLong();
        auto item = records.find(id);
        if (item == records.end()) {
            qDebug() << "Skipping ingredients for unknown menu item:" << id;
            continue;
        }

        const IngredientType type = static_cast<IngredientType>(ingredientQuery.value(1).toInt());
        item->ingredients.insert(type, ingredientQuery.value(2).toDouble());
    }

    for (auto item = records.cbegin(); item != records.cend(); ++item) {
        menuItems.insert(item.key(), new MenuItem(
            item.key(), item->name, item->category, item->price, item->ingredients));
    }
    return menuItems;
}

QMap<OrderId, Order*> StorageManager::loadOrders() {
    QMap<OrderId, Order*> orders;
    QMap<OrderId, QMap<MenuItemId, quint16>> itemsByOrder;

    QSqlQuery itemQuery(db);
    if (!itemQuery.exec(
            "SELECT order_id, menu_item_id, quantity "
            "FROM order_items ORDER BY order_id, menu_item_id")) {
        qDebug() << "Could not load order items:" << itemQuery.lastError().text();
        return orders;
    }

    while (itemQuery.next()) {
        const OrderId orderId = itemQuery.value(0).toULongLong();
        const MenuItemId menuItemId = itemQuery.value(1).toULongLong();
        itemsByOrder[orderId].insert(menuItemId, static_cast<quint16>(itemQuery.value(2).toUInt()));
    }

    QSqlQuery orderQuery(db);
    if (!orderQuery.exec(
            "SELECT id, status, customer_id, date_purchased, price, tax, "
            "final_price, loyalty_points_used, loyalty_points_earned, "
            "account_credit_used, amount_charged "
            "FROM orders ORDER BY id")) {
        qDebug() << "Could not load orders:" << orderQuery.lastError().text();
        return orders;
    }

    while (orderQuery.next()) {
        const OrderId id = orderQuery.value(0).toULongLong();
        const int statusValue = orderQuery.value(1).toInt();
        const QDate datePurchased = QDate::fromString(orderQuery.value(3).toString(), Qt::ISODate);
        if (!datePurchased.isValid()
            || statusValue < static_cast<int>(OrderStatus::InProgress)
            || statusValue > static_cast<int>(OrderStatus::Cancelled)) {
            qDebug() << "Skipping order with invalid date or status:" << id;
            continue;
        }

        Order::Numbers numbers;
        numbers.price = orderQuery.value(4).toULongLong();
        numbers.tax = orderQuery.value(5).toULongLong();
        numbers.finalPrice = orderQuery.value(6).toULongLong();
        numbers.loyaltyPointsUsed = orderQuery.value(7).toULongLong();
        numbers.loyaltyPointsEarned = orderQuery.value(8).toULongLong();
        numbers.accountCreditUsed = orderQuery.value(9).toULongLong();
        numbers.amountCharged = orderQuery.value(10).toULongLong();

        UserId customer = orderQuery.value(2).toULongLong();
        Order* order = new Order(itemsByOrder.value(id), numbers, id, datePurchased, customer);
        // Need to add order to user's history
        dynamic_cast<CustomerAccount*>(usersById[customer])->addOrderDirectlyToHistory(id);
        order->updateStatus(static_cast<OrderStatus>(statusValue));
        orders.insert(id, order);

        if (id >= nextAvailableOrderId) {
            nextAvailableOrderId = id + 1;
        }
    }

    return orders;
}

QMap<OrderId, Order*> constructDummyOrders(QMap<UserId, UserAccount*>& users, QMap<MenuItemId, MenuItem*>& menu, OrderId& orderIdCounter) {
    QRandomGenerator generator;
    generator.seed(QTime::currentTime().msec());

    QMap<OrderId, Order*> orders;
    for (UserId user : users.keys()) {
        CustomerAccount* customer = dynamic_cast<CustomerAccount*>(users[user]);
        if (customer == nullptr) {
            continue;
        }

        for (int orderIndex = 0; orderIndex < 5; ++orderIndex) {
            QMap<MenuItemId, quint16> items;
            Money::Cents price = 0;
            for (int itemIndex = 0; itemIndex < 3; ++itemIndex) {
                MenuItemId item = menu.keys()[generator.bounded(menu.size())];
                if (!items.contains(item)) {
                    items[item] = 1;
                } else {
                    items[item] += 1;
                }
                price += menu[item]->getPrice();
            }
            OrderId id = orderIdCounter++;
            //orders.insert(id, new Order(items, Order::computeNumbers(price, 0, 0), id, QDate(generator.bounded(2023, 2027), orderIndex % 12 + 1, generator.bounded(31)), user));
            //previous insert was broken need date and status
            const int year  = generator.bounded(2023,2027);
            const int month  = orderIndex % 12 +1;
            const int day  = generator.bounded(1, QDate(year,month,1).daysInMonth() + 1);
            const QDate datePuchased(year,month,day);
            Order* order =  new Order(items, Order::computeNumbers(price, 0, 0), id, datePuchased, user);
            order->updateStatus(orderIndex % 2 ==  0 ? OrderStatus::PickedUp : OrderStatus::Cancelled);
            orders.insert(id,order);
            customer->setCurrentOrder(id);
            customer->moveCurrentOrderToHistory();
        }
    }
    return orders;
}

QMap<MenuItemId, MenuItem*> constructDummyMenu() {
    QMap<MenuItemId, MenuItem*> menu;
    MenuItemId currentItemId = 1000;
    menu.insert(currentItemId, new MenuItem(currentItemId, "Hot Coffee", MenuCategory::HotBeverage, 250, {
        {IngredientType::CoffeeBeans, 18}
    }));
    ++currentItemId;
    menu.insert(currentItemId, new MenuItem(currentItemId, "Green Tea", MenuCategory::HotBeverage, 150, {
        {IngredientType::GreenTeaBag, 1}
    }));
    ++currentItemId;
    menu.insert(currentItemId, new MenuItem(currentItemId, "Black Tea", MenuCategory::HotBeverage, 150, {
        {IngredientType::BlackTeaBag, 1}
    }));
    ++currentItemId;
    menu.insert(currentItemId, new MenuItem(currentItemId, "Hot Chocolate", MenuCategory::HotBeverage, 200, {
        {IngredientType::ChocolatePowder, 25},
        {IngredientType::Milk, 200}
    }));
    ++currentItemId;
    menu.insert(currentItemId, new MenuItem(currentItemId, "Grilled Bread", MenuCategory::Sandwich, 900, {
        {IngredientType::Bread, 1}
    }));
    ++currentItemId;
    menu.insert(currentItemId, new MenuItem(currentItemId, "BLT", MenuCategory::Sandwich, 900, {
        {IngredientType::Bread, 2},
        {IngredientType::Bacon, 75},
        {IngredientType::Lettuce, 20},
        {IngredientType::Tomato, 40}
    }));
    ++currentItemId;
    menu.insert(currentItemId, new MenuItem(currentItemId, "Ice Cream Sandwich", MenuCategory::Sandwich, 700, {
        {IngredientType::Bread, 2},
        {IngredientType::IceCream, 100}
    }));
    ++currentItemId;
    menu.insert(currentItemId, new MenuItem(currentItemId, "Egg Sandwich", MenuCategory::Sandwich, 650, {
        {IngredientType::Bread, 2},
        {IngredientType::Eggs, 1}
    }));
    ++currentItemId;
    menu.insert(currentItemId, new MenuItem(currentItemId, "Iced Coffee", MenuCategory::ColdBeverage, 250, {
        {IngredientType::CoffeeBeans, 18},
        {IngredientType::Ice, 5}
    }));
    ++currentItemId;
    menu.insert(currentItemId, new MenuItem(currentItemId, "Milkshake", MenuCategory::ColdBeverage, 250, {
        {IngredientType::IceCream, 100},
        {IngredientType::Milk, 200}
    }));
    ++currentItemId;
    menu.insert(currentItemId, new MenuItem(currentItemId, "Bread Shake", MenuCategory::ColdBeverage, 250, {
        {IngredientType::Bread, 2},
        {IngredientType::Ice, 9}
    }));
    return menu;
}

StorageManager::StorageManager() {
    db = QSqlDatabase::addDatabase("QSQLITE");
    QString dbPath = QCoreApplication::applicationDirPath() + "/dragonEndPOS.sqlite3";

    db.setDatabaseName(dbPath);

    if(!db.open()){
        qDebug() << "DB Error:" << db.lastError().text();
        return;
    }

    menuItemsById = loadMenuItems();
    usersById = loadUsers();
    ordersById = loadOrders();
}

StorageManager::~StorageManager() {}

OrderQueue& StorageManager::getOrderQueueMut() {
    return incompleteOrders;
}

const OrderQueue& StorageManager::getOrderQueue() const {
    return incompleteOrders;
}

const QMap<UserId, UserAccount*>& StorageManager::getUsers() const {
    return usersById;
}

QMap<UserId, UserAccount*>& StorageManager::getUsersMut() {
    return usersById;
}

const QMap<OrderId, Order*>& StorageManager::getOrders() const {
    return ordersById;
}

QMap<OrderId, Order*>& StorageManager::getOrdersMut() {
    return ordersById;
}

const QMap<MenuItemId, MenuItem*>& StorageManager::getMenu() const {
    return menuItemsById;
}

QMap<MenuItemId, MenuItem*>& StorageManager::getMenuMut() {
    return menuItemsById;
}


OrderId StorageManager::getNextAvailableOrderId() {
    return nextAvailableOrderId++;
}
