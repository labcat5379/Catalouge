#ifndef CATALOUGE_H
#define CATALOUGE_H

#include "itemDialog.h"
#include "item.h"
#include "userdialog.h"
#include "user.h"
#include "settingsdialog.h"
#include "settings.h"
#include <QtWidgets>

QT_BEGIN_NAMESPACE
namespace Ui {
class CatalougeWindow;
}
QT_END_NAMESPACE

class Catalouge : public QMainWindow
{
    Q_OBJECT

public:
    Catalouge(QWidget *parent = nullptr);
    ~Catalouge();


private slots:

    // void on_pushButton_pressed();

    // void remove_widget();

    // void on_addItemButton_pressed();

    // void acceptNewItem(item* newItem);

    void acceptNewUser(User* newUser);

    void acceptNewItem(Item* newItem);

    void deleteItem(Item* item);

    void deleteUser(User* user);

    void on_addPropButt_clicked();

    void on_addUserButt_clicked();

    void on_addCostumeButt_clicked();


    // void tabChanged(int index);

    void checkOutChosen(User* chosenUser);

    void clearCheckOutScroll();

    void clearCheckOutUser();

    void addCheckOutUsers();

    void checkingOutItem();

    void checkingInItem(QWidget* widget);

    // void addCheckInItems();

    void itemUpdated(Item* item);

    void userUpdated(User* user);

    // void assignUserString(Item* item, QString userName);

    // void createItemsFromJson();

    // void saveItemToJson(Item* item);

    void updateItemsJson();

    void updateUsersJson();

    void initJson();

    // void finitJson();

    // void acceptCostumeImage(Item* item, QString filePath);

    void itemsSearchBoxEdited();
    void itemsSearchButtonClicked();

    void usersSearchBoxEdited();
    void usersSearchButtonClicked();


    void checkOutSearchBoxEdited();
    void checkOutSearchButtonClicked();

    void checkInSearchBoxEdited();
    void checkInSearchButtonClicked();

    void anySearchBoxEdited(QString currentText, QScrollArea* scrollArea);
    bool anySearchButtonClicked(QScrollArea* scrollArea);

    void openSettings();
    void applySettings();
    void loadSettings();

    void createCheckOutList(User* user);

private:
    void remove_widget();
    ItemDialog* itemDialog;
    UserDialog* userDialog;
    QList<Item*> items;
    QList<User*> users;

    SettingsDialog* settingsDialog;

    // dir / file strings
    QString dataDirString;
    QString itemDirString;
    QString itemImagesDir;
    QString userDirString;
    QString settingsJSONString;

    // hash map that connects items and users to a qlist of widget*
    QHash<Item*, QList<QPointer<QWidget>>> itemsWidgets;
    QHash<User*, QList<QPointer<QWidget>>>  usersWidgets;

    // checkOut stuff
    User* checkOutUser;

    void addCheckOutItems();

    void cleanQList(QList<QPointer<QWidget>>* widgetsList);

    Item* jsonObjToItem(QJsonObject& itemObject);
    User* jsonObjToUser(QJsonObject& userObject);
    // QJsonArray jItems;
    // QJsonArray jUsers;

    Settings* settings;

    QWidget* itemCreateWidget(QWidget* parent, Item* item);
    QSize itemIconSize;

    void updateItemIconSize();


private:
    Ui::CatalougeWindow *ui;

};
#endif // CATALOUGE_H
