#ifndef APPLICATIONCONTROL_H
#define APPLICATIONCONTROL_H

#include <optional>

#include <QObject>
#include <QString>
#include <QVector>

#include "storage/order.h"
#include "storage/menuitem.h"
#include "storage/orderqueue.h"
#include "storage/useraccount.h"
#include "applicationcontrol/logincontrol.h"
#include "applicationcontrol/logoutcontrol.h"
#include "applicationcontrol/storagecontrol.h"
#include "applicationcontrol/usersessioncontrol.h"
#include "applicationcontrol/customersessioncontrol.h"

// What a cool language
class MainWindow;

class ApplicationControl : public QObject {
    Q_OBJECT
public:
    explicit ApplicationControl(QObject* parent = nullptr);
    ~ApplicationControl();

    // Unfortunately must be a pointer because of c++ weirdness
    std::optional<UserSessionControl*> getSession();

    LoginControl& prepareLoginControl();
    void login(QString nameOrUsername);

    LogoutControl& prepareLogoutControl();
    void logout();

signals:
    // Needed only for these control objects I think
    void loggedIn();
    void loggedOut();

private:
    StorageControl storage;

    // Pointer to allow polymorphism
    std::optional<UserSessionControl*> userSessionControl;
    std::optional<LoginControl> loginControl;
    std::optional<LogoutControl> logoutControl;

    // signature has to match
    void beginUserSession(const UserAccount& user);
    void terminateUserSession();
};

#endif // APPLICATIONCONTROL_H
