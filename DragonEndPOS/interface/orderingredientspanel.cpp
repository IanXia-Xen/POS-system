#include "interface/orderingredientspanel.h"
#include "ui_orderingredientspanel.h"

#include <QTextBrowser>

OrderIngredientsPanel::OrderIngredientsPanel(const Order& order, QWidget *parent) :
    QWidget(parent),
    ui(new Ui::OrderIngredientsPanel)
{
    ui->setupUi(this);

    QTextBrowser* ingredientsPanel = findChild<QTextBrowser*>("ingredients");
    QString ingredientsPanelText;
    for (const MenuItem& item : order.GetItems().keys()) {
        ingredientsPanelText.append(QString("%1x %2:\n").arg(QString::number(order.GetItems()[item]), item.getName()));
        for (const IngredientType ingredient : item.getIngredients().keys()) {
            ingredientsPanelText.append(QString(" - %1x %2\n").arg(QString::number(item.getIngredients()[ingredient]), ingredientName(ingredient)));
        }
    }
    ingredientsPanel->setText(ingredientsPanelText);
}

OrderIngredientsPanel::~OrderIngredientsPanel()
{
    delete ui;
}
