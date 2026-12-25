#include "interface/loginpage.h"

#include <QVBoxLayout>
#include <QFrame>

LoginPage::LoginPage(
    ApplicationControl& application,
    QWidget* parent
)
    : QWidget(parent),
      application(application)
{
    setupUI();
    setupConnections();
}

//login interface
void LoginPage::setupUI()
{
    setObjectName("loginPage");
    setAttribute(Qt::WA_StyledBackground, true);

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);

    //login box area 
    QFrame* loginBox = new QFrame(this);
    loginBox->setObjectName("loginCard");
    loginBox->setFixedWidth(400);
    loginBox->setAttribute(Qt::WA_StyledBackground, true);

    QVBoxLayout* BoxLayout = new QVBoxLayout(loginBox);
    BoxLayout->setContentsMargins(30, 35, 30, 35);
    BoxLayout->setSpacing(15);

    QLabel* welcomeMessage = new QLabel("Welcome", loginBox);
    welcomeMessage->setObjectName("subtitleLabel");
    welcomeMessage->setAlignment(Qt::AlignCenter);
    
    QLabel* title = new QLabel("JIM's DragonEnd Cafe", loginBox);
    title->setObjectName("titleLabel");
    title->setAlignment(Qt::AlignCenter);


    //name/username input area 
    QLabel* usernameLabel = new QLabel(
        "Name or Username", loginBox
    );

    usernameInput = new QLineEdit(loginBox);
    usernameInput->setObjectName("usernameInput");
    usernameInput->setPlaceholderText(
        "Enter your name or username to login"
    );
    usernameInput->setMinimumHeight(50);

    //login + error message
    loginButton = new QPushButton("Log In", loginBox);
    loginButton->setObjectName("loginButton");
    loginButton->setMinimumHeight(50);

    errorLabel = new QLabel(loginBox);
    errorLabel->setObjectName("errorLabel");
    errorLabel->setAlignment(Qt::AlignCenter);
    errorLabel->setWordWrap(true);
    errorLabel->setMinimumHeight(50);

    //add components and center box in window
    BoxLayout->addWidget(title);
    BoxLayout->addWidget(welcomeMessage);
    BoxLayout->addSpacing(10);
    BoxLayout->addWidget(usernameLabel);
    BoxLayout->addWidget(usernameInput);
    BoxLayout->addWidget(loginButton);
    BoxLayout->addWidget(errorLabel);

    mainLayout->addStretch();
    mainLayout->addWidget(loginBox, 0, Qt::AlignCenter);
    mainLayout->addStretch();
}

//stuff to connect ui components
void LoginPage::setupConnections()
{
    connect(loginButton, &QPushButton::clicked,
            this, &LoginPage::attemptLogin);

    connect(usernameInput, &QLineEdit::returnPressed,
            this, &LoginPage::attemptLogin);

    connect(usernameInput, &QLineEdit::textChanged,
            this, [this]() {
        errorLabel->clear();
    });
}

//attempt login
void LoginPage::attemptLogin()
{
    errorLabel->clear();

    QString username = usernameInput->text().trimmed();

    if (username.isEmpty()) {
        handleLoginFailure(
            LoginControl::FailureReason::NoSuchUser
        );
        return;
    }

    //use logincontroller and validate through storage
    LoginControl& loginControl =
        application.prepareLoginControl();

    connect(&loginControl, &LoginControl::failure,
            this, &LoginPage::handleLoginFailure);

    application.login(username);
}

//incorrect login stuff
void LoginPage::handleLoginFailure(
    LoginControl::FailureReason reason
)
{
    Q_UNUSED(reason);

    errorLabel->setText(
        "sorry bud login doesn't work with that name or username"
    );

    usernameInput->setFocus();
    usernameInput->selectAll();
}

void LoginPage::reset()
{
    usernameInput->clear();
    errorLabel->clear();
    usernameInput->setFocus();
}