#include "user.h"

// User::User(QString newName, QString newPerson) : name(newName), person(newPerson)
// {
//     // qInfo() << "new user " << this << " named " << name << " managed by " << person;
// }

User::User(QString newName, QString newPerson)
{
    name = newName;
    person = newPerson;
    uuid = QUuid::createUuidV7();
}

User::User(QString newName, QString newPerson, QUuid newUUID) : User(newName, newPerson)
{
    uuid = newUUID;
}

QWidget* User::createWidget(QWidget* parentWidget, bool isCheckOut)
{
    QWidget* newWidget = new QWidget(parentWidget);
    QPushButton* newButt = new QPushButton(name, newWidget);
    QLayout* newLayout = new QVBoxLayout(newWidget);
    newLayout->addWidget(newButt);
    QLabel* newNameLabel = new QLabel(name, newWidget);
    newLayout ->addWidget(newNameLabel);

    // connect button to slot to then send signal to catalouge
    if (isCheckOut)
    {
        QObject::connect(newButt, &QPushButton::clicked, this, &User::checkOutClicked);
    }
    else
    {
        QObject::connect(newButt, &QPushButton::clicked, this, &User::usersClicked);
    }

    return newWidget;
}

void User::checkOutClicked()
{
    // static int timesCalled = 0;
    // qInfo() << "checkOutClicked() users" << ++timesCalled;

    emit checkOutChosen(this);
}

void User::usersClicked()
{
    // qInfo() << "usersClicked";
    emit sendUserData(this);
}

// void User::checkOutChosen(User* user)
// {

// }

void User::checkOutItem(Item* item)
{
    itemList.append(item);
}

void User::checkInItem(Item* item)
{
    auto i = itemList.begin();

    while(i != itemList.end())
    {
        if (*i == item)
        {
            itemList.erase(i);
            return;
        }
    }

    qFatal("User::checkInItem failed to find the item in itemList");
}

void User::removeItem(Item* item)
{
    QList<Item*>::Iterator it = itemList.begin();

    while (it != itemList.end())
    {
        if (*it == item)
        {
            itemList.erase(it);
        }
        else
        {
            ++it;
        }
    }
}