#ifndef USERHEADER_H
#define USERHEADER_H

#include <QFrame>
#include <QLabel>
#include <QPushButton>
#include <QHBoxLayout>

#include "storage/useraccount.h"

class UserHeader : public QFrame
{
    Q_OBJECT

public:
    UserHeader(const UserAccount& user, QWidget* parent = nullptr);

signals:
    void logout();

private:
    QHBoxLayout* layout;
    QPushButton* logoutButton;
    QLabel* headerText;
    QLabel* subtitleText;
};

#endif // USERHEADER_H
