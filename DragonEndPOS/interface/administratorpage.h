#ifndef ADMINISTRATORPAGE_H
#define ADMINISTRATORPAGE_H

#include <QWidget>

#include "interface/userheader.h"
#include "applicationcontrol/usersessioncontrol.h"

class AdministratorPage : public QWidget
{
    Q_OBJECT

public:
    explicit AdministratorPage(QWidget *parent = nullptr);

signals:
    void logoutRequested();

private:
    UserHeader* header;

    UserSessionControl& session();
};

#endif // ADMINISTRATORPAGE_H
