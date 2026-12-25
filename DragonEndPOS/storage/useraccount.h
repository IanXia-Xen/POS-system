#ifndef USERACCOUNT_H
#define USERACCOUNT_H

#include <QString>

#include "typedefs.h"

class UserAccount {
public:
    UserAccount(UserId id, QString name, QString username);
    virtual ~UserAccount();

    UserId getId() const;
    QString getName() const;
    QString getUsername() const;

protected:
    UserId id;
    QString name;
    QString username;
};

#endif // USERACCOUNT_H
