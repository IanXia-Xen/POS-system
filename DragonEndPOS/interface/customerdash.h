#ifndef CUSTOMERDASH_H
#define CUSTOMERDASH_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QFrame>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QTableWidget>
#include <QVector>

#include "typedefs.h"
#include "storage/order.h"
#include "applicationcontrol/customersessioncontrol.h"

class CustomerDash : public QWidget
{
    Q_OBJECT

public:
    explicit CustomerDash(QWidget* parent = nullptr);

    void loadDashboard(const CustomerSessionControl& session);

    void reset();

signals:
    void backRequested();
    void logoutRequested();
    void accountRequested();
    void cancelOrderRequested();

private:
    QLabel* loyaltyLabel;
    QLabel* creditLabel;

    QLabel* currentOrderLabel;
    QLabel* currentDetailsLabel;

    QTableWidget* historyTable;
    QVector<QString> historyDetails;

    QPushButton* backButton;
    QPushButton* logoutButton;
    QPushButton* accountButton;
    QPushButton* cancelButton;

    void setupUI();
    void setupConnections();

    QFrame* createHeader();
    QHBoxLayout* createBalances();
    QFrame* createCurrentOrder();
    QFrame* createOrderHistory();
    QHBoxLayout* createNavigation();

    QFrame* createBalanceCard(
        const QString& title,
        QLabel*& valueLabel,
        const QString& defaultValue
    );

    void setBalances(const CustomerAccount& customer);

    void displayCurrentOrder(
        const Order* order,
        const CustomerSessionControl& session
    );

    void displayOrderHistory(
        const CustomerSessionControl& session
    );

    QString formatOrderItems(
        const Order& order,
        const CustomerSessionControl& session
    ) const;

    QString formatOrderDetails(
        const Order& order,
        const CustomerSessionControl& session
    ) const;

    
    void confirmCancellation();
    void showOrderDetails(int row);

    void clearCurrentOrder();

    void addHistoryRow(
        const Order& order,
        const CustomerSessionControl& session
    );
};

#endif // CUSTOMERDASHBOARD_H