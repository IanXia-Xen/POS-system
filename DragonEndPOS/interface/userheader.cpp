#include "userheader.h"

UserHeader::UserHeader(const UserAccount& user, QWidget* parent)
    : QFrame(parent)
{
    setObjectName("header");
    setFixedHeight(100);
    layout = new QHBoxLayout(this);

    QWidget* headerTextSegment = new QWidget(this);
    QVBoxLayout* headerTextLayout = new QVBoxLayout(headerTextSegment);

    headerText = new QLabel("JIM's DragonEnd Cafe", headerTextSegment);
    headerText->setObjectName("titleLabel");
    subtitleText = new QLabel(QString("Welcome, %1").arg(user.getName()), headerTextSegment);
    subtitleText->setObjectName("subtitleLabel");

    logoutButton = new QPushButton("Log Out", this);
    connect(logoutButton, &QPushButton::clicked, this, &UserHeader::logout);

    headerTextLayout->addWidget(headerText);
    headerTextLayout->addWidget(subtitleText);

    layout->addWidget(headerTextSegment);
    layout->addStretch();
    layout->addWidget(logoutButton);
}
