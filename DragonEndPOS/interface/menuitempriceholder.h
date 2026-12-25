#ifndef MENUITEMCARD_H
#define MENUITEMCARD_H

#include <QFrame>
#include <QLabel>
#include <QPushButton>

#include "typedefs.h"

class MenuItemPriceCard : public QFrame
{
    Q_OBJECT

public:
    explicit MenuItemPriceCard(
        MenuItemId id,
        const QString& name,
        Money::Cents price,
        QWidget* parent = nullptr
    );

signals:
    void editRequested(MenuItemId id);

private:
    MenuItemId itemId;

    QLabel* nameLabel;
    QLabel* priceLabel;

    QPushButton* editButton;
};

#endif
