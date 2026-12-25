#ifndef SETMENUITEMPRICECONTROL_H
#define SETMENUITEMPRICECONTROL_H

#include <QObject>

#include "applicationcontrol/storagecontrol.h"

class SetMenuItemPriceControl : public QObject
{
    Q_OBJECT

public:
    enum class FailureReason {

    };
    explicit SetMenuItemPriceControl(StorageControl& storage, MenuItemId item, QObject *parent = nullptr);

public slots:
    void setMenuItemPrice(Money::Cents price);

signals:
    void success();
    void failure(FailureReason reason);

private:
    StorageControl& storage;
    MenuItemId item;
};

#endif // SETMENUITEMPRICECONTROL_H
