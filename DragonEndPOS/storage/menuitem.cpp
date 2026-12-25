#include "storage/menuitem.h"

MenuItem::MenuItem(MenuItemId id, QString name, MenuCategory category, Money::Cents price, QMap<IngredientType, double> ingredients)
    : id(id)
    , name(name)
    , category(category)
    , price(price)
    , ingredients(ingredients)
{}

MenuItemId MenuItem::getId() const {
    return id;
}

QString MenuItem::getName() const {
    return name;
}

Money::Cents MenuItem::getPrice() const {
    return price;
}

void MenuItem::setPrice(Money::Cents price) {
    this->price = price;
}

const QMap<IngredientType, double>& MenuItem::getIngredients() const {
    return ingredients;
}

MenuCategory MenuItem::getCategory() const {
    return category;
}
