#ifndef KITCHENSTAFFSESSIONCONTROL_H
#define KITCHENSTAFFSESSIONCONTROL_H

#include <optional>

#include <QList>
#include <QString>

#include "storage/orderqueue.h"
#include "applicationcontrol/usersessioncontrol.h"
#include "storage/kitchenstaffaccount.h"
#include "applicationcontrol/completeordercontrol.h"

class StorageControl;

class KitchenStaffSessionControl : public UserSessionControl {
    Q_OBJECT

public:
    explicit KitchenStaffSessionControl(StorageControl& storage, UserId user, QObject* parent = nullptr);

    const KitchenStaffAccount& getKitchenStaffUser() const;
    QVector<const Order*> getOrderQueue() const;
    QMap<const MenuItem*, quint16> getMenuItemsForOrder(OrderId order) const;

    CompleteOrderControl& prepareCompleteOrderControl(OrderId order);
    void completeOrder();

private:
    std::optional<CompleteOrderControl> completeOrderControl;
};

#endif
