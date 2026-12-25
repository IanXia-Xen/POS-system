#include "changedetailscontrol.h"

ChangeDetailsControl::ChangeDetailsControl(StorageControl& storage, UserId user, QObject *parent)
    : QObject(parent)
    , storage(storage)
    , user(user)
{}

void ChangeDetailsControl::changeDetails(QString email, QString address) {
    storage.updateUserEmail(user, email);
    storage.updateUserAddress(user, address);
    emit success();
}
