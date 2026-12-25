#include "storage/useraccount.h"

UserAccount::UserAccount(UserId id, QString name, QString username)
    : id(id)
    , name(name)
    , username(username)
{}

UserAccount::~UserAccount() {}

UserId UserAccount::getId() const {
    return id;
}

QString UserAccount::getName() const {
    return name;
}

QString UserAccount::getUsername() const {
    return username;
}
