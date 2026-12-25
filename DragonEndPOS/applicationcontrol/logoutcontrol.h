#ifndef LOGOUTCONTROL_H
#define LOGOUTCONTROL_H

#include <QObject>

class LogoutControl : public QObject {
    Q_OBJECT

public:
    explicit LogoutControl(QObject *parent = nullptr);

    void logout();
signals:
    void success();
};

#endif // LOGOUTCONTROL_H
