#include "applicationcontrol/applicationcontrol.h"
#include "applicationcontrol/customersessioncontrol.h"
#include "storage/customeraccount.h"
#include "applicationcontrol/kitchenstaffsessioncontrol.h"
#include "applicationcontrol/cashiersessioncontrol.h"
#include "applicationcontrol/managersessioncontrol.h"

ApplicationControl::ApplicationControl(QObject* parent)
    : QObject(parent)
{
    setObjectName("Gary");
}

ApplicationControl::~ApplicationControl() {
    if (userSessionControl.has_value()) {
        terminateUserSession();
    }
}

std::optional<UserSessionControl*> ApplicationControl::getSession() {
    if (userSessionControl.has_value()) {
        return userSessionControl.value();
    } else {
        return {};
    }
}

LoginControl& ApplicationControl::prepareLoginControl() {
    loginControl.emplace(storage);
    connect(&loginControl.value(), &LoginControl::success, this, &ApplicationControl::beginUserSession);
    return loginControl.value();
}

void ApplicationControl::login(QString nameOrUsername) {
    loginControl.value().login(nameOrUsername);
    loginControl.reset();
}

LogoutControl& ApplicationControl::prepareLogoutControl() {
    logoutControl.emplace();
    connect(&logoutControl.value(), &LogoutControl::success, this, &ApplicationControl::terminateUserSession);
    return logoutControl.value();
}

void ApplicationControl::logout() {
    logoutControl.value().logout();
    logoutControl.reset();
}

//ian: revamped so that theres a customer only one and a generic one 
void ApplicationControl::beginUserSession(const UserAccount& user) {
    if (dynamic_cast<const CustomerAccount*>(&user)) {
        userSessionControl.emplace(new CustomerSessionControl(storage, user.getId()));
    } else if (dynamic_cast<const KitchenStaffAccount*>(&user)) {
        userSessionControl.emplace(new KitchenStaffSessionControl(storage, user.getId()));
    } else if (dynamic_cast<const CashierAccount*>(&user)) {
        userSessionControl.emplace(new CashierSessionControl(storage, user.getId()));
    } else if (dynamic_cast<const ManagerAccount*>(&user)) {
        userSessionControl.emplace(new ManagerSessionControl(storage, user.getId()));
    } else {
        userSessionControl.emplace(
            new UserSessionControl(storage, user.getId())
        );
    }

    emit loggedIn();
}

void ApplicationControl::terminateUserSession() {
    delete userSessionControl.value();
    userSessionControl = {};
    emit loggedOut();
}
