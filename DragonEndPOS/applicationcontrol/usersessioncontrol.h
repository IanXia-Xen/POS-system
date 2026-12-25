#ifndef USERSESSIONCONTROL_H
#define USERSESSIONCONTROL_H

#include <optional>

#include <QObject>

#include "storage/useraccount.h"
#include "applicationcontrol/storagecontrol.h"

class UserSessionControl : public QObject {
    Q_OBJECT

public:
    explicit UserSessionControl(StorageControl& storage, UserId user, QObject* parent = nullptr);

    const UserAccount& getUser() const;
protected:
    StorageControl& storage;
    const UserId user;
};

#endif
