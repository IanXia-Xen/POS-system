#ifndef LOGINCONTROL_H
#define LOGINCONTROL_H

#include <QObject>
#include <QString>

#include "storage/useraccount.h"

//classes i probs need
class StorageControl;
class UserSessionControl;

class LoginControl : public QObject {
    Q_OBJECT

public:
    enum class FailureReason {
        NoSuchUser,
    };

    explicit LoginControl(const StorageControl& storage, QObject* parent = nullptr);

    void login(QString nameOrUsername);

signals:
    void success(const UserAccount& user);
    void failure(FailureReason reason);

private:
    const StorageControl& storage;
};

#endif
