#ifndef CASHIERPAGE_H
#define CASHIERPAGE_H

#include <QWidget>
#include <QStackedWidget>
#include <QVBoxLayout>
#include <QPushButton>

#include "applicationcontrol/usersessioncontrol.h"
#include "applicationcontrol/cashiersessioncontrol.h"
#include "interface/userheader.h"

class MainWindow;
class CashierPage : public QWidget
{
    Q_OBJECT

public:
    explicit CashierPage(QWidget *parent = nullptr);

signals:
    void logoutRequested();

private slots:
    void handlePickUpOrder(OrderId order);

private:
    void setupUi();
    void refreshOrders();

    CashierSessionControl& session();

    MainWindow& mainWindow;

    UserHeader* header;

    QWidget* ordersPage;
    QWidget* ordersContainer;
    QVBoxLayout* ordersLayout;
    QLabel* orderQueueLabel;
};

#endif // CASHIERPAGE_H
