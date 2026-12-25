#ifndef CASHIERSESSIONCONTROL_H
#define CASHIERSESSIONCONTROL_H

#include "applicationcontrol/usersessioncontrol.h"
#include "applicationcontrol/markorderpickedupcontrol.h"

class CashierSessionControl : public UserSessionControl
{
    Q_OBJECT

public:
    explicit CashierSessionControl(StorageControl& storage, UserId cashier, QObject *parent = nullptr);

    const CashierAccount& getCashier() const;
    // pointers again :(
    const QVector<const Order*> getCompletedOrders() const;

    MarkOrderPickedUpControl& prepareMarkOrderPickedUpControl(OrderId order);
    void markOrderPickedUp();
private:
    std::optional<MarkOrderPickedUpControl> markOrderPickedUpControl;
};

#endif // CASHIERSESSIONCONTROL_H
