#ifndef CHANGEDETAILSCONTROL_H
#define CHANGEDETAILSCONTROL_H

#include <QObject>

#include "applicationcontrol/storagecontrol.h"

class ChangeDetailsControl : public QObject
{
    Q_OBJECT
public:
    enum class FailureReason {

    };
    explicit ChangeDetailsControl(StorageControl& storage, UserId user, QObject *parent = nullptr);

public slots:
    void changeDetails(QString email, QString address);

signals:
    void success();
    void failure(FailureReason reason);

private:
    StorageControl& storage;
    UserId user;
};

#endif // CHANGEDETAILSCONTROL_H
