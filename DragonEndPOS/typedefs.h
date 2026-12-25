#ifndef TYPEDEFS_H
#define TYPEDEFS_H

#include <QString>
#include <QDate>
#include <QLayout>
#include <QWidget>

// for clarity when dealing with money
namespace Money {
    //typedef quint64 Cents;
    using Cents = quint64;
    using Dollars = quint64;

    inline Dollars toDollarsRoundedDown(Cents amount) {
        return amount / 100;
    }

    inline Cents toCents(Dollars amount) {
        return amount * 100;
    }

    inline QString centsToString(Cents amount) {
        return QString("%1$").arg((double)amount / 100, 0, 'f', 2);
    }
}

// It's very importart to NEVER construct these outside of the storage subsystem
// The storage subsystem knows which are valid and which are not
// So only use the ones that you get back from it, don't make your own
using UserId = quint64;
using OrderId = quint64;
using MenuItemId = quint64;

enum class MenuCategory {
    Sandwich,
    HotBeverage,
    ColdBeverage
};

enum class UserRole {
    Customer,
    KitchenStaff,
    Cashier,
    Manager,
    Administrator
};

enum class OrderStatus {
    InProgress,
    Completed,
    PickedUp,
    Cancelled,
};

enum class IngredientType {
    Eggs,
    Milk,
    CoffeeBeans,
    ChocolatePowder,
    Bread,
    Cream,
    GreenTeaBag,
    BlackTeaBag,
    Lettuce,
    Tomato,
    Bacon,
    IceCream,
    Ice
};

//inlines in case they want to see the names insteead of the default integer values 
//basically would be easier when we wanna display inventory in Qt
inline QString toString(IngredientType type) {
    switch (type) {
    case IngredientType::Eggs: return "Eggs";
    case IngredientType::Milk: return "Milk";
    case IngredientType::CoffeeBeans: return "Coffee Beans";
    case IngredientType::ChocolatePowder: return "Chocolate Powder";
    case IngredientType::Bread: return "Bread";
    case IngredientType::Cream: return "Cream";
    case IngredientType::GreenTeaBag: return "Green Tea Bag";
    case IngredientType::BlackTeaBag: return "Black Tea Bag";
    case IngredientType::Lettuce: return "Lettuce";
    case IngredientType::Tomato: return "Tomato";
    case IngredientType::Bacon: return "Bacon";
    case IngredientType::IceCream: return "Ice Cream";
    case IngredientType::Ice: return "Ice";
    default: return "<UNKNOWN INGREDIENT TYPE>";
    }
}

inline QString toString(MenuCategory category) {
    switch (category) {
    case MenuCategory::Sandwich: return "Sandwich";
    case MenuCategory::HotBeverage: return "Hot Beverage";
    case MenuCategory::ColdBeverage: return "Cold Beverage";
    default: return "<UNKNOWN MENU CATEGORY>";
    }
}

inline QString toString(UserRole role) {
    switch (role) {
    case UserRole::Customer: return "Customer";
    case UserRole::KitchenStaff: return "Kitchen Staff";
    case UserRole::Cashier: return "Cashier";
    case UserRole::Manager: return "Manager";
    case UserRole::Administrator: return "Administrator";
    default: return "<UNKNOWN USER ROLE>";
    }
}

inline QString toString(OrderStatus status) {
    switch (status) {
    case OrderStatus::InProgress: return "In Progress";
    case OrderStatus::Completed: return "Completed";
    case OrderStatus::PickedUp: return "Picked Up";
    case OrderStatus::Cancelled: return "Cancelled";
    default: return "<UNKNOWN ORDER STATUS>";
    }
}

#endif
