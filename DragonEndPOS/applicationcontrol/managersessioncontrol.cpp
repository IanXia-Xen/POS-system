#include "applicationcontrol/managersessioncontrol.h"

ManagerSessionControl::ManagerSessionControl(StorageControl& storage, UserId manager, QObject* parent)
    : UserSessionControl(storage, manager, parent)
{}

const ManagerAccount& ManagerSessionControl::getManager() const {
    return dynamic_cast<const ManagerAccount&>(storage.getUserById(user));
}

const QMap<MenuItemId, MenuItem*>& ManagerSessionControl::getMenu() const {
    return storage.getMenu();
}

SetMenuItemPriceControl& ManagerSessionControl::prepareSetMenuItemPriceControl(MenuItemId item) {
    setMenuItemPriceControl.emplace(storage, item);
    return setMenuItemPriceControl.value();
}

void ManagerSessionControl::setMenuItemPrice(Money::Cents price) {
    setMenuItemPriceControl.value().setMenuItemPrice(price);
    setMenuItemPriceControl.reset();
}
