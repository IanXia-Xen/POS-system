#ifndef CANCELORDERCONTROL_H
#define CANCELORDERCONTROL_H

#include <QObject>

#include "applicationcontrol/storagecontrol.h"

class CancelOrderControl : public QObject {
    Q_OBJECT

public:
    enum class FailureReason {
        NoCurrentOrder,
    };

    explicit CancelOrderControl(StorageControl& storage, UserId customer, QObject *parent = nullptr);

    const QMap<MenuItemId, MenuItem*>& getMenu() const;
public slots:
    void cancelOrder();

signals:
    void success();
    void failure(FailureReason reason);

private:
    const UserId customer;
    StorageControl& storage;
};

#endif // CANCELORDERCONTROL_H
