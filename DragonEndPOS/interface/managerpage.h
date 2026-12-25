#ifndef MANAGERPAGE_H
#define MANAGERPAGE_H

#include <QWidget>

#include "applicationcontrol/usersessioncontrol.h"
#include "interface/userheader.h"
#include "applicationcontrol/managersessioncontrol.h"

class MainWindow;
class ManagerPage : public QWidget
{
    Q_OBJECT
public:
    explicit ManagerPage(QWidget *parent = nullptr);

signals:
    void logoutRequested();

private slots:
    void handleEditRequested(MenuItemId item);

private:
    void setupUi();
    void displayMenu();

    ManagerSessionControl& session();

    MainWindow& mainWindow;

    UserHeader* header;

    QWidget* menuPage;

    QPushButton* allButton;
    QPushButton* sandwichButton;
    QPushButton* hotBeverageButton;
    QPushButton* coldBeverageButton;
    QLabel* editingLabel;
    QLabel* categoryLabel;

    QFrame* bottomBar;
    QHBoxLayout* bottomLayout;

    QWidget* menuContainer;
    QGridLayout* menuGridLayout;

    std::optional<MenuCategory> currentCategory;
};

#endif // MANAGERPAGE_H
