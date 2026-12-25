#ifndef KITCHENSTAFFPAGE_H
#define KITCHENSTAFFPAGE_H

#include <QWidget>
#include <QStackedWidget>
#include <QVBoxLayout>
#include <QPushButton>

#include "applicationcontrol/usersessioncontrol.h"
#include "applicationcontrol/kitchenstaffsessioncontrol.h"
#include "interface/userheader.h"

class MainWindow;
class KitchenStaffPage : public QWidget
{
    Q_OBJECT

public:
    explicit KitchenStaffPage(QWidget *parent = nullptr);

signals:
    void logoutRequested();

private slots:
    void viewOrder(OrderId order);
    void handleCompleteOrder(OrderId order);

private:
    void setupUi();
    void refreshOrderQueue();
    void refreshOrderDetailsPage(const Order& order);
    KitchenStaffSessionControl& session();

    MainWindow& mainWindow;

    UserHeader* header;

    QStackedWidget* kitchenStaffPages;
    QWidget* orderQueuePage;
    QWidget* orderDetailsPage;
    QWidget* orderQueueContainer;
    QVBoxLayout* orderQueueLayout;
    QVBoxLayout* orderDetailsLayout;
    QLabel* orderQueueLabel;

    QPushButton* orderDetailsBackButton;
    QPushButton* orderDetailsCompleteButton;
};

#endif // KITCHENSTAFFPAGE_H
