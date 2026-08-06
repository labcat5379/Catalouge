#ifndef USER_H
#define USER_H

#include "qobject.h"
#include "item.h"
#include "QObject"
class User : public QObject
{
    Q_OBJECT

public:
    // User();
    User(QString newName, QString newPerson);
    User(QString newName, QString newPerson, QUuid newUUID);
    // ~User();

    // void createWidget(QWidget* parentWidget);
    // QWidget* getWidget() {return widget;}
    QWidget* createWidget(QWidget* parentWidget, bool isCheckOut);

    QString getName() {return name;}

    void checkOutItem(Item* item);

    void checkInItem(Item* item);

    void removeItem(Item* item);

    friend class Catalouge;
    friend class UserDialog;

private:
    QString name;
    QString person;
    QList<Item*> itemList;
    QUuid uuid;


    // QWidget* widget;
    // QVBoxLayout* layout;
    // QPushButton* butt;
    // QLabel* nameLabel;

signals:
    void checkOutChosen(User* user);
    void sendUserData(User* user);

private slots:
    void checkOutClicked();
    void usersClicked();
};

#endif // USER_H
