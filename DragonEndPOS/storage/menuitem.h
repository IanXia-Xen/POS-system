#ifndef MENU_ITEM_H
#define MENU_ITEM_H

#include <QMap>
#include <QHash>
#include <QMainWindow>

#include "typedefs.h"

class MenuItem {
public:
    explicit MenuItem(MenuItemId id, QString name, MenuCategory category, Money::Cents price, QMap<IngredientType, double> ingredients);

    MenuItemId getId() const;
    QString getName() const;
    MenuCategory getCategory() const;
    Money::Cents getPrice() const;
    const QMap<IngredientType, double>& getIngredients() const;

    //so give managers smth like this if they need to alter a recipe
    void setIngredientQuantity(IngredientType type, double quantity);
    void setPrice(Money::Cents price);

    bool operator<(const MenuItem& other) const {
        return qHash(name) < qHash(other.name);
    }

private:
    MenuItemId id;
    QString name;
    MenuCategory category;
    Money::Cents price;

    //key value pair for ingredient ---> quantity needed for 1
    QMap<IngredientType, double> ingredients;

};

#endif // MENU_ITEM_H
