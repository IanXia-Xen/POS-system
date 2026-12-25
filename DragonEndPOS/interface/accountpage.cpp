#include "accountpage.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QFrame>
#include <QMessageBox>
#include <QRegularExpression>
#include <QDebug>


AccountPage::AccountPage(QWidget* parent)
    : QWidget(parent)
{
    setObjectName("accountPage");

    setupUI();
    setupConnections();
    reset();
}

//want navigation stuff at bootom 
void AccountPage::setupUI()
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(15);
    mainLayout->addWidget(createHeader());
    mainLayout->addWidget(createAccountDetails(), 1);
    mainLayout->addLayout(createBalances());
    mainLayout->addLayout(createNavigation());
}


//header
QFrame* AccountPage::createHeader()
{
    QFrame* header = new QFrame(this);
    header->setObjectName("header");

    QHBoxLayout* layout = new QHBoxLayout(header);
    QLabel* title = new QLabel("My Account");

    title->setObjectName("titleLabel");

    logoutButton = new QPushButton("Log Out");
    logoutButton->setObjectName("logoutButton");

    layout->addWidget(title);
    layout->addStretch();
    layout->addWidget(logoutButton);

    return header;
}


//personal info portion --> need to separate into editable and non editable 
QFrame* AccountPage::createAccountDetails()
{
    QFrame* accountFrame = new QFrame(this);
    accountFrame->setObjectName("accountFrame");

    QVBoxLayout* layout = new QVBoxLayout(accountFrame);
    layout->setContentsMargins(25, 25, 25, 25);
    layout->setSpacing(12);

    nameLabel = new QLabel();
    nameLabel->setObjectName("accountName");
    nameLabel->setTextFormat(Qt::PlainText);

    QLabel* accountType = new QLabel("Customer Account");

    accountType->setStyleSheet(
        "color: #807f7f; font-size: 14px;"
    );

    layout->addWidget(nameLabel);
    layout->addWidget(accountType);

    QFrame* separator = new QFrame(accountFrame);
    separator->setFrameShape(QFrame::HLine);
    separator->setStyleSheet(
        "color: #f8f5f5;"
    );

    layout->addWidget(separator);

    //editable
    emailInput = new QLineEdit();
    addressInput = new QLineEdit();

    emailInput->setObjectName("emailInput");
    addressInput->setObjectName("addressInput");

    emailInput->setPlaceholderText("Enter email address");
    addressInput->setPlaceholderText("Enter home address");

    emailInput->setReadOnly(true);
    addressInput->setReadOnly(true);

    //non editable
    usernameLabel = new QLabel();
    loyaltyNumberLabel = new QLabel();

    usernameLabel->setTextFormat(Qt::PlainText);
    loyaltyNumberLabel->setTextFormat(Qt::PlainText);

    //idk i was having trouble with teh spacing and formatting so try verically
    addAccountField(
        layout,
        "Username",
        usernameLabel
    );

    addAccountField(
        layout,
        "Loyalty Number",
        loyaltyNumberLabel
    );

    addAccountField(
        layout,
        "Email Address",
        emailInput
    );

    addAccountField(
        layout,
        "Home Address",
        addressInput
    );

    layout->addLayout(createEditControls());
    layout->addStretch();

    return accountFrame;
}

//helper for adding field 
void AccountPage::addAccountField(
    QVBoxLayout* layout,
    const QString& title,
    QWidget* field)
{
    QLabel* label = new QLabel(title);
    label->setObjectName("accountFieldLabel");
    layout->addWidget(label);
    layout->addWidget(field);
}

//actyal buttons for editing
QHBoxLayout* AccountPage::createEditControls()
{
    QHBoxLayout* layout = new QHBoxLayout();
    editButton = new QPushButton("Edit Details");
    saveButton = new QPushButton("Save Changes");
    cancelButton = new QPushButton("Cancel");

    editButton->setObjectName("editButton");
    saveButton->setObjectName("saveButton");
    cancelButton->setObjectName("cancelButton");

    //these two should only show after edit button is clicked
    saveButton->hide();
    cancelButton->hide();

    layout->addStretch();
    layout->addWidget(editButton);
    layout->addWidget(cancelButton);
    layout->addWidget(saveButton);

    return layout;
}

QFrame* AccountPage::createBalanceCard(
    const QString& title,
    QLabel*& valueLabel,
    const QString& defaultValue)
{
    QFrame* card = new QFrame(this);
    card->setObjectName("balanceCard");

    QVBoxLayout* layout = new QVBoxLayout(card);
    layout->setContentsMargins(15, 15, 15, 15);
    layout->setSpacing(8);

    QLabel* titleLabel = new QLabel(title);
    titleLabel->setStyleSheet(
        "color: #6e6c6c;"
        "font-size: 14px;"
    );

    valueLabel = new QLabel(defaultValue);
    valueLabel->setObjectName("balanceValue");

    layout->addWidget(titleLabel);
    layout->addWidget(valueLabel);

    return card;
}

//loyalty/credit portion
QHBoxLayout* AccountPage::createBalances()
{
    QHBoxLayout* layout = new QHBoxLayout();
    layout->setSpacing(15);

    QFrame* loyaltyCard = createBalanceCard(
        "Loyalty Points Balance",
        loyaltyBalanceLabel,
        "0"
    );

    QFrame* creditCard = createBalanceCard(
        "Account Credit Balance",
        creditBalanceLabel,
        "$0.00"
    );

    layout->addWidget(loyaltyCard, 1);
    layout->addWidget(creditCard, 1);

    return layout;
}

//nav buttons
QHBoxLayout* AccountPage::createNavigation()
{
    QHBoxLayout* layout = new QHBoxLayout();
    layout->setSpacing(15);
    backButton = new QPushButton("Back to Menu");
    historyButton = new QPushButton("Order History");
    backButton->setObjectName("Back Button");
    historyButton->setObjectName("History Button");
    backButton->setMinimumHeight(45);
    historyButton->setMinimumHeight(45);

    layout->addWidget(backButton, 1);
    layout->addWidget(historyButton, 1);

    return layout;
}

void AccountPage::setupConnections()
{
    connect(
        backButton,
        &QPushButton::clicked,
        this,
        &AccountPage::backRequested
    );

    connect(
        logoutButton,
        &QPushButton::clicked,
        this,
        &AccountPage::logoutRequested
    );

    connect(
        historyButton,
        &QPushButton::clicked,
        this,
        &AccountPage::historyRequested
    );

    connect(
        editButton,
        &QPushButton::clicked,
        this,
        [this]()
        {
            setEditingEnabled(true);
        }
    );

    connect(
        saveButton,
        &QPushButton::clicked,
        this,
        &AccountPage::saveChanges
    );

    connect(
        cancelButton,
        &QPushButton::clicked,
        this,
        &AccountPage::cancelChanges
    );
}


//enable/disable editting of emial/address
void AccountPage::setEditingEnabled(bool enabled)
{
    emailInput->setReadOnly(!enabled);
    addressInput->setReadOnly(!enabled);

    editButton->setVisible(!enabled);
    saveButton->setVisible(enabled);
    cancelButton->setVisible(enabled);

    if (enabled)
    {
        emailInput->setFocus();
    }
}


//make sure new info is valid
bool AccountPage::validateInput() const
{
    QString email = emailInput->text().trimmed();

    QString address = addressInput->text().trimmed();

    //cant be empty
    if (email.isEmpty() || address.isEmpty())
    {
        return false;
    }

    //basic formatting with a @smth .smth
    QRegularExpression emailFormat(
        R"(^[^\s@]+@[^\s@]+\.[^\s@]+$)"
    );

    if (!emailFormat.match(email).hasMatch())
    {
        return false;
    }

    return true;
}


//save in backend
void AccountPage::saveChanges()
{
    if (!validateInput())
    {
        QMessageBox::warning(
            this,
            "Sorry bud thats invalid",
            "Enter valid email and address"
        );

        return;
    }

    QString email = emailInput->text().trimmed();
    QString address = addressInput->text().trimmed();

    //if no change then dont emit --> disable and return 
    if (email == originalEmail &&
        address == originalAddress)
    {
        setEditingEnabled(false);

        return;
    }

    emit updateAccountRequested(email, address);
}

//successful update 
void AccountPage::handleUpdateSuccess() {
    originalEmail = emailInput->text().trimmed();
    originalAddress = addressInput->text().trimmed();

    emailInput->setText(originalEmail);
    addressInput->setText(originalAddress);


    setEditingEnabled(false);
    QMessageBox::information(
        this,
        "Nice bud you updated your account",
        "Youre all good... GEEEG"
    );
}


//cancel --> restore original 
void AccountPage::cancelChanges()
{
    emailInput->setText(originalEmail);
    addressInput->setText(originalAddress);

    setEditingEnabled(false);
}


//load info from storage
void AccountPage::loadAccount(
    const CustomerAccount& customer)
{
    nameLabel->setText(customer.getName());
    usernameLabel->setText(customer.getUsername());

    // Replace with the correct loyalty number getter
    // once the backend implementation is available
    loyaltyNumberLabel->setText("Unavailable");

    //store original --> in case cancel
    originalEmail = customer.getEmail();
    originalAddress = customer.getAddress();

    //display stuff 
    emailInput->setText(originalEmail);
    addressInput->setText(originalAddress);
    loyaltyBalanceLabel->setText(
        QString::number(customer.getLoyaltyPoints())
    );

    creditBalanceLabel->setText(
        Money::centsToString(customer.getAccountCredit())
    );

    //should start in readonly 
    setEditingEnabled(false);
}


//clear everything 
void AccountPage::reset()
{
    nameLabel->clear();
    usernameLabel->clear();
    loyaltyNumberLabel->clear();
    emailInput->clear();
    addressInput->clear();
    originalEmail.clear();
    originalAddress.clear();
    loyaltyBalanceLabel->setText("0");
    creditBalanceLabel->setText("$0.00");

    setEditingEnabled(false);
}
