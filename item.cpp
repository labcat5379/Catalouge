#include "item.h"
#include "user.h"
// #include "qpushbutton.h"
// #include <QObject>/*
// #include <QWidget>*/
#include <QtWidgets>

// item::~item()
// {
//     if (layout != nullptr)
//     {
//         while (layout->count() != 0)
//         {
//             QLayoutItem* layoutItem = layout->takeAt(0);
//             delete layoutItem->widget();
//         }
//         delete layout;
//     }
// }

// QHBoxLayout* Item::getHBoxLayout()
// {
//     return layout;
// }

QWidget* Item::createWidget(QWidget* parentWidget, QPixmap pixmap)//, bool isCheckOut)
{
    // widget = new QWidget(parentWidget);
    // layout = new QVBoxLayout(widget);
    // butt = new QPushButton(name, widget);
    // layout->addWidget(butt);
    // idLabel = new QLabel(name, widget);
    // layout->addWidget(idLabel);
    // // QObject::connect(butt, &QPushButton::pressed, this, &Catalouge::remove_widget);
    // // QObject::connect(tempButt, &QPushButton::pressed, this, &item::tempButtPress);
    // QObject::connect(butt, &QPushButton::pressed, this, &Item::buttonPressed);
    QWidget* widget = new QWidget(parentWidget);
    QPushButton* butt = new QPushButton(name, widget);
    QLabel* label = new QLabel(name, widget);
    QVBoxLayout* layout = new QVBoxLayout(widget);
    if (!pixmap.isNull())
    {
        // if icon was provided, add to button
        butt->setIconSize(pixmap.size());
        butt->setIcon(pixmap);
    }
    layout->addWidget(butt);
    layout->addWidget(label);

    // // connect
    // if (isCheckOut)
    // {
    //     QObject::connect(butt, &QPushButton::clicked, this, &Item::checkOutClicked);
    // }
    // else
    // {
    //     QObject::connect(butt, &QPushButton::clicked, this, &Item::itemsClicked);
    // }

    return widget;

}


Item::Item(QString newName, bool newIsProp)
{
    qInfo() << "creating item with new name " << newName << " and newIsProp " << newIsProp;
    checkOutTo = nullptr;
    name = newName;
    isProp = newIsProp;

    // set variables to null or false
    // QString are null (basically empty)
    id = 0;
    partOfSet = false;
    multiples = false;
    damaged = false;
    handWash = false;
    dryClean = false;
    other = false;
    machine = false;
    spot = false;


    uuid = QUuid::createUuidV7();
}

Item::Item(QString newName, bool newIsProp, QUuid newUUID) : Item(newName, newIsProp)
{
    qInfo() << "creating new item with newUUID = " << newUUID.toString();
    uuid = newUUID;
}

void Item::ddAddItem(QComboBox* dd, QString text)
{
    // dont add if empty string, set index to the beginning (where empty string is)
    if (text == "")
    {
        dd->setCurrentIndex(0);
        return;
    }
    int index = dd->findText(text);
    if (index == -1)
    {
        // not in dd yet
        dd->addItem(text);
        index = dd->findText(text);
    }
    // is in dd, index correct
    dd->setCurrentIndex(index);
}

void Item::checkOutClicked()
{
    // qInfo() << "check out item clciked" << this << "named " << this->name;
    // qInfo() << "item checkoutclicked object " << QObject::sender();
    // qInfo() << "item checkoutclicked widget " << qobject_cast<QWidget*>(QObject::sender())->parentWidget();
    qobject_cast<QWidget*>(QObject::sender())->parentWidget()->deleteLater();
    emit checkingOutItem();
}

void Item::itemsClicked()
{
    // qInfo() << "items itme clciked" << this << "named " << this->name;
    emit sendItemData(this);
}

void Item::assignUser(User* user)
{
    if (checkOutTo != nullptr)
    {
        qFatal("Item::assignUser called but item already assigned");
    }
    checkOutTo = user;
}

void Item::checkInClicked()
{
    emit checkingIn(qobject_cast<QWidget*>(QObject::sender()->parent()));
}


Item* Item::fromJson(QJsonObject* object)
{
    Item* item = nullptr;
    if (QJsonValue JName = object->value("name"); JName.isString())
    {
        // nested if, sorry!
        if (QJsonValue JIsProp = object->value("isProp"); JIsProp.isBool())
        {
            item = new Item(JName.toString(), JIsProp.toBool());
        }
        else
        {
            qFatal("Item::fromJson JIsProp.isBool() false");
        }
    }
    else
    {
        qFatal("Item::fromJson JName.isString() false");
    }

    if (item == nullptr)
    {
        qFatal("the other checks in Item::fromJson failed, item was not set");
    }

    // overlapping data

    // QStrings
    if(QJsonValue v = object->value("location"); v.isString() && !(v.toString().isEmpty()))
    {
        item->location = v.toString();
    }

    if(QJsonValue v = object->value("partOfSetText"); v.isString() && !(v.toString().isEmpty()))
    {
        item->partOfSetText = v.toString();
    }

    if(QJsonValue v = object->value("multiplesText"); v.isString() && !(v.toString().isEmpty()))
    {
        item->multiplesText = v.toString();
    }

    if(QJsonValue v = object->value("replacementCost"); v.isString() && !(v.toString().isEmpty()))
    {
        item->replacementCost = v.toString();
    }

    if(QJsonValue v = object->value("rentalCost"); v.isString() && !(v.toString().isEmpty()))
    {
        item->rentalCost = v.toString();
    }

    if(QJsonValue v = object->value("designer"); v.isString() && !(v.toString().isEmpty()))
    {
        item->designer = v.toString();
    }

    if(QJsonValue v = object->value("notes"); v.isString() && !(v.toString().isEmpty()))
    {
        item->notes = v.toString();
    }


    // bools
    if(QJsonValue v = object->value("partOfSet"); v.isBool())
    {
        item->partOfSet = v.toBool();
    }

    if(QJsonValue v = object->value("multiples"); v.isBool())
    {
        item->multiples = v.toBool();
    }

    if(QJsonValue v = object->value("damaged"); v.isBool())
    {
        item->damaged = v.toBool();
    }

    // qInt32 (double
    if(QJsonValue v = object->value("id"); v.isString() && !(v.toString().isEmpty()))
    {
        item->id = v.toDouble();
    }

    // costume specific
    // if(!(item->isProp))
    // {
    if(QJsonValue v = object->value("type"); v.isString() && !(v.toString().isEmpty()))
    {
        item->type = v.toString();
    }

    if(QJsonValue v = object->value("color"); v.isString() && !(v.toString().isEmpty()))
    {
        item->color = v.toString();
    }

    if(QJsonValue v = object->value("timePeriod"); v.isString() && !(v.toString().isEmpty()))
    {
        item->timePeriod = v.toString();
    }

    if(QJsonValue v = object->value("pattern"); v.isString() && !(v.toString().isEmpty()))
    {
        item->pattern = v.toString();
    }

    if(QJsonValue v = object->value("fabric"); v.isString() && !(v.toString().isEmpty()))
    {
        item->fabric = v.toString();
    }

    if(QJsonValue v = object->value("texture"); v.isString() && !(v.toString().isEmpty()))
    {
        item->texture = v.toString();
    }

    if(QJsonValue v = object->value("texture"); v.isString() && !(v.toString().isEmpty()))
    {
        item->texture = v.toString();
    }

    if(QJsonValue v = object->value("handWash"); v.isBool())
    {
        item->handWash = v.toBool();
    }
    if(QJsonValue v = object->value("dryClean"); v.isBool())
    {
        item->dryClean = v.toBool();
    }
    if(QJsonValue v = object->value("other"); v.isBool())
    {
        item->other = v.toBool();
    }
    if(QJsonValue v = object->value("machine"); v.isBool())
    {
        item->machine = v.toBool();
    }
    if(QJsonValue v = object->value("spot"); v.isBool())
    {
        item->spot = v.toBool();
    }


    return item;
}


// QJsonObject Item::toJson()
// {
//     QJsonObject object;

//     // required data
//     object.insert("name", name);
//     object.insert("isProp", isProp);

//     //QStrings
//     if(checkOutTo != nullptr)
//     {
//         object.insert("checkingOutToString", checkOutTo->getName());
//     }


//     if(!(location.isEmpty()))
//     {
//         object.insert("location", location);
//     }

//     if(!(partOfSetText.isEmpty()))
//     {
//         object.insert("partOfSetText", partOfSetText);
//     }

//     if(!(multiplesText.isEmpty()))
//     {
//         object.insert("multiplesText", multiplesText);
//     }

//     if(!(replacementCost.isEmpty()))
//     {
//         object.insert("replacementCost", replacementCost);
//     }

//     if(!(rentalCost.isEmpty()))
//     {
//         object.insert("rentalCost", rentalCost);
//     }

//     if(!(designer.isEmpty()))
//     {
//         object.insert("designer", designer);
//     }

//     if(!(notes.isEmpty()))
//     {
//         object.insert("notes", notes);
//     }

//     // bools

//     if (partOfSet)
//     {
//         object.insert("partOfSet", partOfSet);
//     }

//     if (multiples)
//     {
//         object.insert("multiples", multiples);
//     }

//     if (damaged)
//     {
//         object.insert("damaged", damaged);
//     }

//     // qint32

//     if (id != 0)
//     {
//         object.insert("id", id);
//     }

//     return object;
// }
