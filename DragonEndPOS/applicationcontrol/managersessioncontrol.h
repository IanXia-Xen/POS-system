#ifndef MANAGERSESSIONCONTROL_H
#define MANAGERSESSIONCONTROL_H

#include <optional>

#include <QObject>

#include "applicationcontrol/usersessioncontrol.h"
#include "applicationcontrol/storagecontrol.h"
#include "applicationcontrol/setmenuitempricecontrol.h"

class ManagerSessionControl : public UserSessionControl
{
    Q_OBJECT

public:
    enum class FailureReason {

    };

    ManagerSessionControl(StorageControl& storage, UserId manager, QObject* parent = nullptr);
    const ManagerAccount& getManager() const;
    const QMap<MenuItemId, MenuItem*>& getMenu() const;

    SetMenuItemPriceControl& prepareSetMenuItemPriceControl(MenuItemId item);
    void setMenuItemPrice(Money::Cents price);
private:
    std::optional<SetMenuItemPriceControl> setMenuItemPriceControl;
};

#endif // MANAGERSESSIONCONTROL_H
