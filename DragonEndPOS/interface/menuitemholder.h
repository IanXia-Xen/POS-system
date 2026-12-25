#ifndef MENUITEMCARD_H
#define MENUITEMCARD_H

#include <QFrame>
#include <QLabel>
#include <QPushButton>

#include "typedefs.h"

class MenuItemCard : public QFrame
{
    Q_OBJECT

//YEAH NGL I TRIED TO DO WIDE CODE BUT I JUST ACNT MAN THAT SHIT BOUTTA GIEV ME AN ANEURYSM 
public:
    explicit MenuItemCard(
        MenuItemId id,
        const QString& name,
        Money::Cents price,
        const QString& imagePath = QString(),
        QWidget* parent = nullptr
    );

signals:
    void addRequested(MenuItemId id);

private:
    MenuItemId itemId;

    QLabel* imageLabel;
    QLabel* nameLabel;
    QLabel* priceLabel;

    QPushButton* addButton;
};

#endif