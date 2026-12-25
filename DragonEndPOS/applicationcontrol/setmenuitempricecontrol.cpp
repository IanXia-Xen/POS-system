#include "setmenuitempricecontrol.h"

SetMenuItemPriceControl::SetMenuItemPriceControl(StorageControl& storage, MenuItemId item, QObject *parent)
    : QObject(parent)
    , storage(storage)
    , item(item)
{}

void SetMenuItemPriceControl::setMenuItemPrice(Money::Cents price) {
    storage.setMenuItemPrice(item, price);
    emit success();
}
