#include "interface/menuitemholder.h"

#include <QVBoxLayout>
#include <QPixmap>

MenuItemCard::MenuItemCard(
    MenuItemId id,
    const QString& name,
    Money::Cents price,
    const QString& imagePath,
    QWidget* parent
)
    : QFrame(parent),
      itemId(id)
{
    setObjectName("menuItemCard");
    setMinimumSize(200, 225);

    //image placeholder and load if given 
    imageLabel = new QLabel(this);
    imageLabel->setObjectName("itemImage");
    imageLabel->setAlignment(Qt::AlignCenter);
    imageLabel->setFixedHeight(100);

    QPixmap image(imagePath);

    if (!image.isNull()) {
        imageLabel->setPixmap(
            image.scaled(
                150,
                100,
                Qt::KeepAspectRatio,
                Qt::SmoothTransformation
            )
        );
    } else 
    {
        imageLabel->setText("No Image");
    }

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

    addButton = new QPushButton("+ Add", this);
    addButton->setObjectName("addButton");

    QVBoxLayout* layout = new QVBoxLayout(this);

    layout->setContentsMargins(15, 15, 15, 15);
    layout->setSpacing(8);
    layout->addWidget(imageLabel);
    layout->addWidget(nameLabel);
    layout->addWidget(priceLabel);
    layout->addStretch();
    layout->addWidget(addButton);

    connect(
        addButton,
        &QPushButton::clicked,
        this,
        [this]() {emit addRequested(itemId);}
    );
}