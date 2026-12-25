#include "interface/menuitempriceholder.h"

#include <QVBoxLayout>
#include <QPixmap>

MenuItemPriceCard::MenuItemPriceCard(
    MenuItemId id,
    const QString& name,
    Money::Cents price,
    QWidget* parent
)
    : QFrame(parent),
      itemId(id)
{
    setObjectName("menuItemCard");
    setMinimumSize(200, 100);

    //product info
    nameLabel = new QLabel(name, this);
    nameLabel->setObjectName("itemName");
    nameLabel->setWordWrap(true);

    priceLabel = new QLabel(
        QString("$%1").arg(
            static_cast<double>(price) / 100,
            0, 'f', 2
        ),
        this
    );

    priceLabel->setObjectName("itemPrice");

    editButton = new QPushButton("Edit", this);
    editButton->setObjectName("addButton");

    QVBoxLayout* layout = new QVBoxLayout(this);

    layout->setContentsMargins(15, 15, 15, 15);
    layout->setSpacing(8);
    layout->addWidget(nameLabel);
    layout->addWidget(priceLabel);
    layout->addStretch();
    layout->addWidget(editButton);

    connect(
        editButton,
        &QPushButton::clicked,
        this,
        [this]() {emit editRequested(itemId);}
    );
}
