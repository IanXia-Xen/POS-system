#ifndef ACCOUNTPAGE_H
#define ACCOUNTPAGE_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QFrame>
#include <QHBoxLayout>
#include <QVBoxLayout>

#include "storage/customeraccount.h"

class AccountPage : public QWidget
{
    Q_OBJECT

public:
    explicit AccountPage(QWidget* parent = nullptr);

    void loadAccount(const CustomerAccount& customer);

    void reset();

    void handleUpdateSuccess();

signals:
    void backRequested();
    void logoutRequested();
    void historyRequested();

    void updateAccountRequested(
        const QString& email,
        const QString& address
    );

private:
    QLabel* nameLabel;
    QLabel* usernameLabel;
    QLabel* loyaltyNumberLabel;

    QLineEdit* emailInput;
    QLineEdit* addressInput;

    QLabel* loyaltyBalanceLabel;
    QLabel* creditBalanceLabel;

    QPushButton* backButton;
    QPushButton* logoutButton;
    QPushButton* historyButton;

    QPushButton* editButton;
    QPushButton* saveButton;
    QPushButton* cancelButton;

    QString originalEmail;
    QString originalAddress;

    void setupUI();
    void setupConnections();

    QFrame* createHeader();
    QFrame* createAccountDetails();

    QHBoxLayout* createBalances();
    QHBoxLayout* createNavigation();
    QHBoxLayout* createEditControls();

    QFrame* createBalanceCard(
        const QString& title,
        QLabel*& valueLabel,
        const QString& defaultValue
    );

    void setEditingEnabled(bool enabled);
    void saveChanges();
    void cancelChanges();

    bool validateInput() const;

    void addAccountField(
        QVBoxLayout* layout,
        const QString& title,
        QWidget* field
    );
};

#endif // ACCOUNTPAGE_H