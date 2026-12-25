#ifndef ORDERINGREDIENTSPANEL_H
#define ORDERINGREDIENTSPANEL_H

#include <QWidget>
#include "storage/order.h"

namespace Ui {
class OrderIngredientsPanel;
}

class OrderIngredientsPanel : public QWidget {
    Q_OBJECT

public:
    explicit OrderIngredientsPanel(const Order& order, QWidget *parent = nullptr);
    ~OrderIngredientsPanel();

private:
    Ui::OrderIngredientsPanel *ui;
};

#endif // ORDERINGREDIENTSPANEL_H
