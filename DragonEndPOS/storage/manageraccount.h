#ifndef MANAGER_H
#define MANAGER_H

#include "storage/useraccount.h"

class ManagerAccount : public UserAccount {
public:
    ManagerAccount(UserId id, QString name, QString username) : UserAccount(id, name, username) {}
};


#endif // ADMINISTRATOR_H
