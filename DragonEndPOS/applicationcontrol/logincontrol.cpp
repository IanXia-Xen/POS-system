#include "applicationcontrol/logincontrol.h"

#include <QDebug>

#include "applicationcontrol/storagecontrol.h"
#include "applicationcontrol/usersessioncontrol.h"

//save pointers to storage and session control objects
LoginControl::LoginControl(const StorageControl& storage, QObject* parent)
    : QObject(parent)
    , storage(storage)
{}

void LoginControl::login(QString nameOrUsername) {
    std::optional<UserId> user = storage.getUserIdByNameOrUsername(nameOrUsername);
    if (user.has_value()) {
        emit success(storage.getUserById(user.value()));
    } else {
        emit failure(FailureReason::NoSuchUser);
    }
}
