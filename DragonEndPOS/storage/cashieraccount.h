#ifndef CASHIER_H
#define CASHIER_H

#include "storage/useraccount.h"

class CashierAccount : public UserAccount {
public:
    CashierAccount(UserId id, QString name, QString username) : UserAccount(id, name, username) {}
};

#endif // CASHIER_H
