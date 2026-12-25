#include "applicationcontrol/logoutcontrol.h"

LogoutControl::LogoutControl(QObject *parent)
    : QObject(parent)
{}

void LogoutControl::logout() {
    emit success();
}
