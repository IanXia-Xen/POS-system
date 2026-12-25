//ian: yeah i fucking hate using Qt Creator so I just change it here
#ifndef LOGINPAGE_H
#define LOGINPAGE_H

#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>

#include "applicationcontrol/applicationcontrol.h"

class LoginPage : public QWidget
{
    Q_OBJECT

public:
    explicit LoginPage(
        ApplicationControl& application,
        QWidget* parent = nullptr
    );

    void reset();

private:
    ApplicationControl& application;

    QLineEdit* usernameInput;
    QPushButton* loginButton;
    QLabel* errorLabel;

    void setupUI();
    void setupConnections();
    void attemptLogin();

    void handleLoginFailure(
        LoginControl::FailureReason reason
    );
};

#endif // LOGINPAGE_H