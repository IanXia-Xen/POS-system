#include "applicationcontrol/usersessioncontrol.h"

#include "applicationcontrol/storagecontrol.h"

UserSessionControl::UserSessionControl(StorageControl& storage, UserId user, QObject* parent)
    : QObject(parent)
    , storage(storage)
    , user(user)
{}

const UserAccount& UserSessionControl::getUser() const {
    return storage.getUserById(user);
}
