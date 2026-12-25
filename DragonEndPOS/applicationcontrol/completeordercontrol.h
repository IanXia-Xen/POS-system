#ifndef COMPLETEORDERCONTROL_H
#define COMPLETEORDERCONTROL_H

#include <optional>

#include <QObject>
#include <QString>

#include "typedefs.h"

class StorageControl;
class UserSessionControl;

class CompleteOrderControl : public QObject {
    Q_OBJECT

public:
    enum class FailureReason {
        OrderNotInProgress,
    };

    explicit CompleteOrderControl(StorageControl& storage, OrderId order, QObject* parent = nullptr);

public slots:
    void completeOrder();

signals:
    void success(OrderId order);
    void failure(FailureReason reason);

private:
    const OrderId order;
    StorageControl& storage;
};

#endif
