#ifndef MARKORDERPICKEDUPCONTROL_H
#define MARKORDERPICKEDUPCONTROL_H

#include <QObject>

#include "applicationcontrol/storagecontrol.h"

class MarkOrderPickedUpControl : public QObject {
    Q_OBJECT

public:
    enum class FailureReason {

    };
    explicit MarkOrderPickedUpControl(StorageControl& storage, OrderId order, QObject *parent = nullptr);

public slots:
    void markOrderPickedUp();

signals:
    void success();
    void failure(FailureReason reason);

private:
    StorageControl& storage;
    const OrderId order;
};

#endif // MARKORDERPICKEDUPCONTROL_H
