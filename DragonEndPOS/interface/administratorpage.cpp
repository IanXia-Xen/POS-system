#include "administratorpage.h"

#include <QVBoxLayout>

#include "interface/mainwindow.h"

AdministratorPage::AdministratorPage(QWidget *parent)
    : QWidget(parent)
{
    setObjectName("administratorPage");
    setAttribute(Qt::WA_StyledBackground, true);

    QVBoxLayout* rootLayout = new QVBoxLayout(this);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);

    QWidget* rootWidget = new QWidget(this);
    rootLayout->addWidget(rootWidget);

    QVBoxLayout* mainLayout = new QVBoxLayout(rootWidget);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(15);

    header = new UserHeader(session().getUser(), rootWidget);
    mainLayout->addWidget(header);
    connect(
        header,
        &UserHeader::logout,
        this,
        &AdministratorPage::logoutRequested
    );
    mainLayout->addWidget(new QLabel("You are an administrator :)", this));
}

UserSessionControl& AdministratorPage::session() {
    return *dynamic_cast<MainWindow*>(parent())->getSession().value();
}
