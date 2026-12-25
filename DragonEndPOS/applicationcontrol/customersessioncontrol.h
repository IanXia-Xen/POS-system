#ifndef CUSTOMERSESSIONCONTROL_H
#define CUSTOMERSESSIONCONTROL_H

#include <optional>

#include <QObject>
#include <QVector>

#include "storage/order.h"
#include "storage/orderqueue.h"
#include "applicationcontrol/storagecontrol.h"
#include "storage/customeraccount.h"
#include "applicationcontrol/usersessioncontrol.h"
#include "applicationcontrol/placeonlineordercontrol.h"
#include "applicationcontrol/cancelordercontrol.h"
#include "applicationcontrol/changedetailscontrol.h"

class CustomerSessionControl : public UserSessionControl {
    Q_OBJECT

public:
    enum class FailureReason {

    };

    CustomerSessionControl(StorageControl& storage, UserId customer, QObject* parent = nullptr);

    const CustomerAccount& getCustomer() const;
    // pointer because c++ is bad
    QVector<const Order*> getOrderHistory() const;

    PlaceOnlineOrderControl& preparePlaceOnlineOrderControl();
    void cancelPlaceOnlineOrder();
    void placeOnlineOrder();

    CancelOrderControl& prepareCancelOrderControl();
    void cancelOrder();

    ChangeDetailsControl& prepareChangeDetailsControl();
    void changeDetails(QString email, QString address);

    //added for customerdash to get order stuff
    const Order* getCurrentOrder() const;

    const QMap<MenuItemId, MenuItem*>& getMenu() const;

private:
    std::optional<PlaceOnlineOrderControl> placeOnlineOrderControl;
    std::optional<CancelOrderControl> cancelOrderControl;
    std::optional<ChangeDetailsControl> changeDetailsControl;
};

#endif // CUSTOMERSESSIONCONTROL_H
