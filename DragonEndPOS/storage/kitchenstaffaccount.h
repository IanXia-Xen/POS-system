#ifndef KITCHENSTAFFACCOUNT_H
#define KITCHENSTAFFACCOUNT_H

#include "storage/useraccount.h"

class KitchenStaffAccount : public UserAccount {
public:
    KitchenStaffAccount(UserId id, QString name, QString username) : UserAccount(id, name, username) {}
};

#endif // KITCHENSTAFFACCOUNT_H
