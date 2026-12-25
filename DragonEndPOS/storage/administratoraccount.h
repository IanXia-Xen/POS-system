#ifndef ADMINISTRATOR_H
#define ADMINISTRATOR_H

#include "storage/useraccount.h"

class AdministratorAccount : public UserAccount {
public:
    AdministratorAccount(UserId id, QString name, QString username) : UserAccount(id, name, username) {}
};

#endif // ADMINISTRATOR_H
