#ifndef ITEM_H
#define ITEM_H

// #include "qboxlayout.h"
// #include <string>
#include <QWidget>
#include <QtWidgets>
// #include "Prop.h"
// #include "Costume.h"

// used for pointer to the user that checked this item out
class User;

class Item : public QObject
{
    Q_OBJECT

    public:
        // Item();
        // Item(QString n, int i, QWidget* parent);
        // Item(QString n, qint32 i) : name(n), id(i), layout(nullptr) {}
        // Item();

        Item(QString newName, bool newIsProp);
        Item(QString newName, bool newIsProp, QUuid newUUID);
        // QHBoxLayout* getHBoxLayout();
        QWidget* createWidget(QWidget* parentWidget, QPixmap pixmap = QPixmap());//, bool isCheckOut);


        bool getIsProp() {return isProp;};
        User* getCheckOutTo() {return checkOutTo;};
        void assignUser(User* user);

        static void ddAddItem(QComboBox* dd, QString text);

        bool itemMatchSearch(QString currentText);

        // json data saving
        static Item* fromJson(QJsonObject* object);
        // QJsonObject toJson();


        // used for setting data
        friend class ItemDialog;
        // used for displaying data
        friend class Catalouge;


    signals:
        void sendItemData(Item* item);

        void checkingOutItem();

        void checkingIn(QWidget* widget);

    private slots:

        void checkOutClicked();

        void itemsClicked();

        void checkInClicked();

    private:

        // UUID used for file naming / uniqueness
        QUuid uuid;

        // forward declared, should be fine because pointers
        User* checkOutTo;

        // item is used for props and costumes
        bool isProp;


        // requried
        qint64 id;


        // required now until pictures, prop / shared later
        QString name;


        // prop / shared

        QString location;
        bool partOfSet;
        QString partOfSetText;
        bool multiples;
        QString multiplesText;
        QString replacementCost;
        QString rentalCost;
        QString designer;
        bool damaged;
        QString notes;



        // costume only, required

        QString type;
        QString color;

        // costume only, not requried

        QString timePeriod;
        QString pattern;
        QString fabric;
        QString texture;
        // cleaning code depends on function, radio button = enum, mutliple checked at once = all different bools (or one byte / 3 bits)

        bool handWash;
        bool dryClean;
        bool other;
        bool machine;
        bool spot;



    // public:
    //     QString getName() {return name;};
    //     qint32 getID() {return id;};
};

#endif // ITEM_H
