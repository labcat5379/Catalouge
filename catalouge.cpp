#include "catalouge.h"
#include "ui_catalouge.h"
#include "item.h"
#include "user.h"

Catalouge::Catalouge(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::CatalougeWindow)
{
    ui->setupUi(this);

    // addItemDialog = new QDialog(this);
    // addItem = new addItemDialog(this);
    // propDialog = new PropDialog(this);
    itemDialog = new ItemDialog(this);
    userDialog = new UserDialog(this);

    settings = new Settings;
    settingsDialog = new SettingsDialog(settings, this);

    // dialogButtonDefaultFalse(itemDialog);
    // dialogButtonDefaultFalse(userDialog);

    dataDirString = QString("catalougeData");
    itemDirString = QString("catalougeData/items");
    itemImagesDir = QString(itemDirString).append("/itemImages");
    userDirString = QString("catalougeData/users");
    settingsJSONString = QString("catalougeData/settings.json");


    itemDialog->setItemDir(itemDirString, itemImagesDir);


    checkOutUser = nullptr;

    QObject::connect(userDialog, &UserDialog::sendNewUser, this, &Catalouge::acceptNewUser);
    QObject::connect(itemDialog, &ItemDialog::sendNewItem, this, &Catalouge::acceptNewItem);
    // QObject::connect(ui->tabWidget, &QTabWidget::currentChanged, this, &Catalouge::tabChanged);
    QObject::connect(ui->clearCheckOutUserButt, &QPushButton::clicked, this, &Catalouge::clearCheckOutUser);
    QObject::connect(itemDialog, &ItemDialog::itemUpdated, this, &Catalouge::itemUpdated);
    QObject::connect(userDialog, &UserDialog::userUpdated, this, &Catalouge::userUpdated);

    QObject::connect(itemDialog, &ItemDialog::deleteItem, this, &Catalouge::deleteItem);
    QObject::connect(userDialog, &UserDialog::deleteUser, this, &Catalouge::deleteUser);
    // QObject::connect(costumeDialog, &CostumeDialog::sendCostumeImage, this, &Catalouge::acceptCostumeImage);

    // QOBject::connect(userDialog, )

    QObject::connect(ui->searchButtonItems, &QPushButton::clicked, ui->searchInputItems, &QLineEdit::returnPressed);
    QObject::connect(ui->searchInputItems, &QLineEdit::textChanged, this, &Catalouge::itemsSearchBoxEdited);
    QObject::connect(ui->searchInputItems, &QLineEdit::returnPressed, this, &Catalouge::itemsSearchButtonClicked);

    QObject::connect(ui->searchButtonOut, &QPushButton::clicked, ui->searchInputOut, &QLineEdit::returnPressed);
    QObject::connect(ui->searchInputOut, &QLineEdit::textChanged, this, &Catalouge::checkOutSearchBoxEdited);
    QObject::connect(ui->searchInputOut, &QLineEdit::returnPressed, this, &Catalouge::checkOutSearchButtonClicked);

    QObject::connect(ui->searchButtonIn, &QPushButton::clicked, ui->searchInputIn, &QLineEdit::returnPressed);
    QObject::connect(ui->searchInputIn, &QLineEdit::textChanged, this, &Catalouge::checkInSearchBoxEdited);
    QObject::connect(ui->searchInputIn, &QLineEdit::returnPressed, this, &Catalouge::checkInSearchButtonClicked);

    QObject::connect(ui->searchButtonUsers, &QPushButton::clicked, ui->searchInputUsers, &QLineEdit::returnPressed);
    QObject::connect(ui->searchInputUsers, &QLineEdit::textChanged, this, &Catalouge::usersSearchBoxEdited);
    QObject::connect(ui->searchInputUsers, &QLineEdit::returnPressed, this, &Catalouge::usersSearchButtonClicked);

    QObject::connect(ui->actionSettings, &QAction::triggered, this, &Catalouge::openSettings);

    QObject::connect(settingsDialog, &QDialog::accepted, this, &Catalouge::applySettings);

    QObject::connect(userDialog, &UserDialog::createCheckOutList, this, &Catalouge::createCheckOutList);

    initJson();
    loadSettings();

}

Catalouge::~Catalouge()
{
    delete ui;
}

void Catalouge::on_addPropButt_clicked()
{
    itemDialog->newProp();
}

void Catalouge::acceptNewUser(User* newUser)
{
    // add to users tab
    QWidget* scrollWidget = ui->scrollUsers->widget();
    if (scrollWidget == nullptr)
    {
        qFatal("scrollWidget is nullptr from acceptNewUser");
    }
    QVBoxLayout* vLayout = qobject_cast<QVBoxLayout*>(scrollWidget->layout());
    if (vLayout == nullptr)
    {
        qFatal("vLayout is nullptr from acceptNewUser");
    }

    QWidget* newWidget = newUser->createWidget(scrollWidget, false);

    vLayout->insertWidget(vLayout->count() - 1, newWidget);

    // connect sendUserData from newUser to userDialog
    QObject::connect(newUser, &User::sendUserData, userDialog, &UserDialog::setUserData);


    // add user* to Catalouge storage
    QList<QPointer<QWidget>> widgetsList({newWidget});

    // add to checkOut tab if showing users
    if (checkOutUser == nullptr)
    {
        QWidget* scrollWidgetCheckOut = ui->scrollOut->widget();
        if (scrollWidgetCheckOut == nullptr)
        {
            qFatal("scrollWidget is nullptr from acceptNewUser");
        }
        QVBoxLayout* vLayoutCheckOut = qobject_cast<QVBoxLayout*>(scrollWidgetCheckOut->layout());
        if (vLayoutCheckOut == nullptr)
        {
            qFatal("vLayout is nullptr from acceptNewUser");
        }
        QWidget* newWidgetCheckOut = newUser->createWidget(scrollWidgetCheckOut, true);
        vLayoutCheckOut->insertWidget(vLayoutCheckOut->count() - 1, newWidgetCheckOut);

        widgetsList.append(newWidgetCheckOut);
    }

    // used when chosen for checkout
    QObject::connect(newUser, &User::checkOutChosen, this, &Catalouge::checkOutChosen);

    usersWidgets.insert(newUser, widgetsList);

    users.append(newUser);
}

void Catalouge::acceptNewItem(Item* newItem)
{
    // add to items tab
    QWidget* widgetItems = itemCreateWidget(ui->scrollItems->widget(), newItem);//newItem->createWidget(ui->scrollItems->widget(), imagePixmap);//, false);

    // insert widgetItems into the layout of the items scroll widget
    qobject_cast<QVBoxLayout*>(ui->scrollItems->widget()->layout())->insertWidget(ui->scrollItems->widget()->layout()->count() - 1, widgetItems);

    // add to Catalouge storage
    QList<QPointer<QWidget>> widgetsList({widgetItems});

    QObject::connect(newItem, &Item::sendItemData, itemDialog, &ItemDialog::setItemData);

    // connect button to items
    QObject::connect(qobject_cast<QPushButton*>(widgetItems->findChild<QPushButton*>()), &QPushButton::clicked, newItem, &Item::itemsClicked);

    if (checkOutUser != nullptr)
    {
        // add to checkOut
        QWidget* widgetItemsCheckOut = itemCreateWidget(ui->scrollOut->widget(), newItem);//newItem->createWidget(ui->scrollOut->widget(), imagePixmap);//, true);
        qobject_cast<QVBoxLayout*>(ui->scrollOut->widget()->layout())->insertWidget(ui->scrollOut->widget()->layout()->count() - 1, widgetItemsCheckOut);
        // add to widgetsList
        widgetsList.append(widgetItemsCheckOut);

        // connect button to checking out clicked
        QObject::connect(qobject_cast<QPushButton*>(widgetItemsCheckOut->findChild<QPushButton*>()), &QPushButton::clicked, newItem, &Item::checkOutClicked);
    }


    itemsWidgets.insert(newItem, widgetsList);

    QObject::connect(newItem, &Item::checkingOutItem, this, &Catalouge::checkingOutItem);

    QObject::connect(newItem, &Item::checkingIn, this, &Catalouge::checkingInItem);

    items.append(newItem);

    // updateItemsJson();
}

void Catalouge::on_addUserButt_clicked()
{
    userDialog->clear();
    userDialog->open();
}


void Catalouge::on_addCostumeButt_clicked()
{
    itemDialog->newCostume();
    // itemDialog->clear();
    // itemDialog->open();
}

void Catalouge::checkOutChosen(User* user)
{
    // static int timesCalled = 0;
    // qInfo() << "checkOutChosen()" << ++timesCalled << QObject::sender();
    // qInfo() << "catalouge check out chosen " << user;
    checkOutUser = user;
    clearCheckOutScroll();
    ui->checkOutUserLabel->setText(QString("Current Checking out to %1").arg(user->getName()));

    // prepare for items
    addCheckOutItems();
}

void Catalouge::clearCheckOutUser()
{

    // ideally, only call clearUser if user already chosen, but just in case and for temp
    if (checkOutUser != nullptr)
    {

        checkOutUser = nullptr;

        // replace scroll with users
        addCheckOutUsers();

        ui->checkOutUserLabel->setText("Select a user to check out to");
    }
}

void Catalouge::clearCheckOutScroll()
{
    QList<QWidget*> widgets = ui->scrollOut->widget()->findChildren<QWidget*>(Qt::FindChildOption(0));
    for (QWidget* widget: std::as_const(widgets))
    {
        // qInfo() << "delete later " << widget;
        widget->deleteLater();
    }
}

void Catalouge::addCheckOutUsers()
{
    // first, clear, then, add users to scroll
    clearCheckOutScroll();

    for(User* user: std::as_const(users))
    {
        QWidget* scrollWidgetCheckOut = ui->scrollOut->widget();
        if (scrollWidgetCheckOut == nullptr)
        {
            qFatal("scrollWidget is nullptr from acceptNewUser");
        }
        QVBoxLayout* vLayoutCheckOut = qobject_cast<QVBoxLayout*>(scrollWidgetCheckOut->layout());
        if (vLayoutCheckOut == nullptr)
        {
            qFatal("vLayout is nullptr from acceptNewUser");
        }
        QWidget* newWidgetCheckOut = user->createWidget(scrollWidgetCheckOut, true);
        usersWidgets.find(user)->append(newWidgetCheckOut);
        vLayoutCheckOut->insertWidget(vLayoutCheckOut->count() - 1, newWidgetCheckOut);
    }
}

void Catalouge::itemUpdated(Item* item)
{
    // qInfo() << "renaming item data for " << item << " named " << item->name;

    QList<QPointer<QWidget>>* widgetsList = &(itemsWidgets.find(item).value());

    // qInfo() << "widgets list " << *widgetsList;

    // for (const QPointer<QWidget>& widget : std::as_const(widgetsList))
    // {
    //     if (!widget.isNull())
    //     {
    //         widget->findChild<QPushButton*>()->setText(item->name);
    //     }
    // }
    // clean the QList from nullptr
    cleanQList(widgetsList);
    // qInfo() << "clean widgets list " << *widgetsList;

    itemIconSize.scale(settings->itemIconSizeH, settings->itemIconSizeV, Qt::AspectRatioMode(settings->itemIconAspectRatio));
    // rename items now, resize items now
    cleanQList(widgetsList);
    for(QWidget* widget : std::as_const(*widgetsList))
    {
        QFileInfo imageFileInfo(QString(itemImagesDir).append("/").append(item->uuid.toString()).append(".png"));
        QImage imageImage(imageFileInfo.filePath());
        QPixmap imagePixmap;
        imagePixmap.convertFromImage(imageImage);
        imagePixmap = imagePixmap.scaled(itemIconSize, Qt::AspectRatioMode(settings->itemIconAspectRatio));
        // widget->findChild<QLabel*>()->setPixmap(imagePixmap);
        // QLabel imageLabel(widget, )
        widget->findChild<QPushButton*>()->setText(item->name);
        widget->findChild<QPushButton*>()->setIconSize(imagePixmap.size());
        widget->findChild<QPushButton*>()->setIcon(imagePixmap);
    }

    updateItemsJson();
}

void Catalouge::userUpdated(User* user)
{
    QList<QPointer<QWidget>>* widgetsList = &(usersWidgets.find(user).value());

    cleanQList(widgetsList);

    for(QWidget* widget : std::as_const(*widgetsList))
    {
        widget->findChild<QPushButton*>()->setText(user->name);
    }

    updateUsersJson();
}

void Catalouge::addCheckOutItems()
{
    if (checkOutUser == nullptr)
    {
        // don't add any items, but do re-add users. something is probably broken
        addCheckOutUsers();
        return;
    }
    // static int timesCalled = 0;
    // qInfo() << "addCheckOutItems()" << ++timesCalled;
    // first, clear, then, add items to scroll
    clearCheckOutScroll();

    for(Item* item: std::as_const(items))
    {
        if (item->getCheckOutTo() == nullptr)
        {
            QWidget* scrollWidgetCheckOut = ui->scrollOut->widget();
            if (scrollWidgetCheckOut == nullptr)
            {
                qFatal("scrollWidget is nullptr from addCheckoutItems");
            }
            QVBoxLayout* vLayoutCheckOut = qobject_cast<QVBoxLayout*>(scrollWidgetCheckOut->layout());
            if (vLayoutCheckOut == nullptr)
            {
                qFatal("vLayout is nullptr from addCheckoutItems");
            }

            QFileInfo imageFileInfo(QString(itemImagesDir).append("/").append(item->uuid.toString()).append(".png"));
            QImage imageImage(imageFileInfo.filePath());
            QPixmap imagePixmap;
            imagePixmap.convertFromImage(imageImage);

            QWidget* newWidgetCheckOut = itemCreateWidget(scrollWidgetCheckOut, item);//item->createWidget(scrollWidgetCheckOut, imagePixmap);//, true);
            vLayoutCheckOut->insertWidget(vLayoutCheckOut->count() - 1, newWidgetCheckOut);

            // add to itemsWidgets
            itemsWidgets.find(item)->append(newWidgetCheckOut);

            //connect button to check out clicked
            QObject::connect(qobject_cast<QPushButton*>(newWidgetCheckOut->findChild<QPushButton*>()), &QPushButton::clicked, item, &Item::checkOutClicked);
        }
    }
}

void Catalouge::checkingOutItem()
{
    Item* item = qobject_cast<Item*>(QObject::sender());
    if (item == nullptr)
    {
        qFatal("Catalouge::checkingOutItem sender failed to cast to Item*");
    }
    checkOutUser->checkOutItem(item);
    item->assignUser(checkOutUser);

    // add item to checkIn
    QWidget* scrollIn = ui->scrollIn->widget();
    QVBoxLayout* layoutIn = qobject_cast<QVBoxLayout*>(scrollIn->layout());

    QFileInfo imageFileInfo(QString(itemImagesDir).append("/").append(item->uuid.toString()).append(".png"));
    QImage imageImage(imageFileInfo.filePath());
    QPixmap imagePixmap;
    imagePixmap.convertFromImage(imageImage);

    QWidget* itemIn = itemCreateWidget(scrollIn, item);//item->createWidget(scrollIn, imagePixmap);
    layoutIn->insertWidget(layoutIn->count()-1, itemIn);

    QObject::connect(qobject_cast<QPushButton*>(itemIn->findChild<QPushButton*>()), &QPushButton::clicked, item, &Item::checkInClicked);

    itemsWidgets.find(item)->append(itemIn);
    cleanQList(&*itemsWidgets.find(item));
    //userUpdated(checkOutUser); caused seg fault, userWidgets was empty during initJson
    updateUsersJson();
}

void Catalouge::cleanQList(QList<QPointer<QWidget>>* widgetsList)
{
    auto i = widgetsList->begin();
    while(i != widgetsList->end())
    {
        if (i->isNull())
        {
            i = widgetsList->erase(i);
        }
        else
        {
            ++i;
        }
    }
}

void Catalouge::checkingInItem(QWidget* widget)
{
    // qInfo() << "catalouge::checkingInItem sender " << QObject::sender() << " widget " << widget;
    Item* item = qobject_cast<Item*>(QObject::sender());
    if (item == nullptr || widget == nullptr)
    {
        qFatal("item or widget were null, Catalouge::checkingInItem");
    }

    if (item->checkOutTo == nullptr)
    {
        qFatal("checking in a item->checkOutTo nullptr");
    }

    item->checkOutTo->checkInItem(item);

    item->checkOutTo = nullptr;

    // remove item from checkin

    widget->deleteLater();

    // add item to checkOut

    if (checkOutUser != nullptr)
    {
        QWidget* scrollWidget = ui->scrollOut->widget();

        if (scrollWidget == nullptr)
        {
            qFatal("scrollWidget nullptr Cataoulge::checkingInItem");
        }

        QVBoxLayout* layoutOut = qobject_cast<QVBoxLayout*>(scrollWidget->layout());

        if(layoutOut == nullptr)
        {
            qFatal("layoutOut nullptr Catalogue::checkingInItem");
        }

        QFileInfo imageFileInfo(QString(itemImagesDir).append("/").append(item->uuid.toString()).append(".png"));
        QImage imageImage(imageFileInfo.filePath());
        QPixmap imagePixmap;
        imagePixmap.convertFromImage(imageImage);

        QWidget* widgetOut = itemCreateWidget(scrollWidget, item);//item->createWidget(scrollWidget, imagePixmap);
        layoutOut->insertWidget(layoutOut->count() - 1, widgetOut);

        QObject::connect(qobject_cast<QPushButton*>(widgetOut->findChild<QPushButton*>()), &QPushButton::clicked, item, &Item::checkOutClicked);

        itemsWidgets.find(item)->append(widgetOut);

    }
    cleanQList(&*itemsWidgets.find(item));
    updateUsersJson();

}

// void Catalouge::createItemsFromJson()
// {
//     // get Json doc
//     QFile itemsFile("items.json");

//     if (!itemsFile.exists())
//     {
//         qInfo() << "could not find \"items.json\"";
//         return;
//     }

//     // read file, temp
//     if (!itemsFile.open(QIODevice::ReadOnly | QIODevice::Text))
//     {
//         qFatal("failed to open itemsFile");
//     }

//     QByteArray bytes(itemsFile.readAll());

//     QJsonDocument doc(QJsonDocument::fromJson(bytes));

//     QJsonObject object = doc.object();

//     // come back to this after finisihing writeing items
// }

// // i just realized that im never going to call this fucntion

// void Catalouge::saveItemToJson(Item* item)
// {
//         QFile oldFile ("items.json");

//         // crash if failed to rename, we are NOT losing data on this one

//         // if (oldFile.exists() && !oldFile.rename("items_BACKUP.json"))
//         // {
//         //     // failed
//         //     qFatal("Catalouge::saveItemsToJson() failed to rename items.json to items_BACKUP.json");
//         // }
//         // // suceeded, create new file as needed (might be expensive, but eh

//         // QFile newFile("items.json");
//         // if (newFile.exists())
//         // {
//         //     // uhhhh????
//         //     qFatal("Catalouge::saveItemsToJson newFile.exists() true");
//         // }

//         // open the backup in readonly mode
//         oldFile.open(QIODevice::ReadOnly);//OpenMode(QIODevice::ReadOnly));

//         // find the item object in array, or find that it doesnt exist
//         QByteArray bytes = oldFile.readAll();
//         QJsonDocument doc = QJsonDocument::fromJson(bytes);

//         // check if array
//         if (!doc.isArray())
//         {
//             qFatal("Catalouge::saveItemToJson doc.isArray() false");
//         }
//         QJsonArray array = doc.array();

//         qInfo() << array;

// }

// void Catalouge::saveItemsToJson()
// {
//     QFile oldFile ("items.json");
//     // crash if failed to rename, we are NOT losing data on this one
//     if (oldFile.exists() && !oldFile.rename("items_BACKUP.json"))
//     {
//         // failed
//         qFatal("Catalouge::saveItemsToJson() failed to rename items.json to items_BACKUP.json");
//     }
//     // suceeded, create new file as needed (might be expensive, but eh

//     QFile newFile("items.json");
//     if (newFile.exists())
//     {
//         // uhhhh????
//         qFatal("Catalouge::saveItemsToJson newFile.exists() true");
//     }

//     // make array, loop to add items to array, make array top level of doc

//     QJsonArray array;

//     for (Item* item: std::as_const(items))
//     {
//         // make object, add things to object, add to array
//         QJsonObject object;
//         object.insert()
//     }

// }


void Catalouge::initJson()
{
    // directory management
    QDir dataDir("."); // set in constructor
    qInfo() << "dataDir.absolutePath() = " << dataDir.absolutePath();
    dataDir.mkdir(dataDirString);
    dataDir.mkdir(itemDirString);
    dataDir.mkdir(itemImagesDir);
    dataDir.mkdir(userDirString);

    // dataDir.cd(dataDirString);
    // dataDir.cdUp();
    // dataDir.mkdir("items");

    // dataDir.cd("items");

    // create itemImagesDir
    // dataDir.mkdir("");

    //QFile itemsFile("catalougeData/items.json");
    dataDir.cd(itemDirString);
    qInfo() << "initJson dataDir. " << dataDir.dirName();
    QFileInfoList itemInfoList = dataDir.entryInfoList();
    for (const QFileInfo& itemInfo: std::as_const(itemInfoList))
    {
        if(itemInfo.suffix() != "json")
        {
            continue;
        }
        qInfo() << "itemInfo.filePath() = " << itemInfo.filePath();

        QFile itemFile(itemInfo.filePath());
        if(!(itemFile.open(QIODevice::ReadOnly | QIODevice::Text)))
        {
            qInfo() << "Failed to open itemFile with filename " << itemFile.fileName();
            qFatal("Catalouge::initJson() , itemFile.open() returned false");
        }
        QByteArray itemsBytes = itemFile.readAll();

        QJsonDocument itemsDoc = QJsonDocument::fromJson(itemsBytes);

        if (itemsDoc.isArray())
        {
            QJsonArray jItemArray = itemsDoc.array();
            if (jItemArray.isEmpty())
            {
                qInfo() << "Catalouge::initJson() jItemArray for .json file " << itemFile.fileName() << " is empty";
            }
            else
            {
                qInfo() << "Catalouge::initJson() jItemArray for .json file " << itemFile.fileName() << " is NOT empty, loasing json values";

                for (const QJsonValue& value : std::as_const(jItemArray))
                {
                    if (!value.isObject())
                    {
                        // ignore this item
                        continue;
                    }
                    QJsonObject itemObject = value.toObject();
                    acceptNewItem(jsonObjToItem(itemObject));
                }
            }
        }
        else if (itemsDoc.isObject())
        {
            QJsonObject itemObject = itemsDoc.object();
            acceptNewItem(jsonObjToItem(itemObject));
        }
        else
        {
            qInfo() << "itemsDoc for itemFile.fileName = " << itemFile.fileName() << " is not array or obj";
        }
    }

    // do all that again for users
    dataDir.cdUp(); // return to dataDirString
    dataDir.mkdir("users");
    dataDir.cd("users");

    QFileInfoList userInfoList = dataDir.entryInfoList();
    for (const QFileInfo& userInfo: std::as_const(userInfoList))
    {
        if(userInfo.suffix() != "json")
        {
            continue;
        }
        qInfo() << "userInfo.filePath() = " << userInfo.filePath();

        QFile userFile(userInfo.filePath());
        if(!(userFile.open(QIODevice::ReadOnly | QIODevice::Text)))
        {
            qInfo() << "Failed to open userFile with filename " << userFile.fileName();
            qFatal("Catalouge::initJson() , userFile.open() returned false");
        }
        QByteArray userBytes = userFile.readAll();

        QJsonDocument usersDoc = QJsonDocument::fromJson(userBytes);

        if (usersDoc.isArray())
        {
            QJsonArray jUserArray = usersDoc.array();
            if (jUserArray.isEmpty())
            {
                qInfo() << "Catalouge::initJson() jUserArray for .json file " << userFile.fileName() << " is empty";
            }
            else
            {
                qInfo() << "Catalouge::initJson() jUserArray for .json file " << userFile.fileName() << " is NOT empty, loasing json values";

                for (const QJsonValue& value : std::as_const(jUserArray))
                {
                    if (!value.isObject())
                    {
                        // ignore this item
                        continue;
                    }
                    QJsonObject userObject = value.toObject();
                    acceptNewUser(jsonObjToUser(userObject));
                }
            }
        }
        else if (usersDoc.isObject())
        {
            QJsonObject userObject = usersDoc.object();
            acceptNewUser(jsonObjToUser(userObject));
        }
        else
        {
            qInfo() << "usersDoc for userFile.fileName = " << userFile.fileName() << " is not array or obj";
        }
    }
    addCheckOutUsers();



}

Item* Catalouge::jsonObjToItem(QJsonObject& itemObject)
{
    Item* item = new Item(itemObject.find("name").value().toString(), itemObject.find("isProp").value().toBool(), QUuid::fromString(itemObject.find("uuid").value().toString()) );

    if (QJsonObject::Iterator it = itemObject.find("id"); it != itemObject.end())
    {
        item->id = it.value().toInt();
    }
    // shared
    if (QJsonObject::Iterator it = itemObject.find("location"); it != itemObject.end())
    {
        item->location = it.value().toString();
    }
    if (QJsonObject::Iterator it = itemObject.find("partOfSet"); it != itemObject.end())
    {
        item->partOfSet = it.value().toBool();
    }
    if (QJsonObject::Iterator it = itemObject.find("partOfSetText"); it != itemObject.end())
    {
        item->partOfSetText = it.value().toString();
    }
    if (QJsonObject::Iterator it = itemObject.find("multiples"); it != itemObject.end())
    {
        item->multiples = it.value().toBool();
    }
    if (QJsonObject::Iterator it = itemObject.find("multiplesText"); it != itemObject.end())
    {
        item->multiplesText = it.value().toString();
    }

    if (QJsonObject::Iterator it = itemObject.find("handWash"); it != itemObject.end())
    {
        item->handWash = it.value().toBool();
    }
    if (QJsonObject::Iterator it = itemObject.find("dryClean"); it != itemObject.end())
    {
        item->dryClean = it.value().toBool();
    }
    if (QJsonObject::Iterator it = itemObject.find("other"); it != itemObject.end())
    {
        item->other = it.value().toBool();
    }
    if (QJsonObject::Iterator it = itemObject.find("machine"); it != itemObject.end())
    {
        item->machine = it.value().toBool();
    }
    if (QJsonObject::Iterator it = itemObject.find("spot"); it != itemObject.end())
    {
        item->spot = it.value().toBool();
    }

    if (QJsonObject::Iterator it = itemObject.find("replacementCost"); it != itemObject.end())
    {
        item->replacementCost = it.value().toString();
    }
    if (QJsonObject::Iterator it = itemObject.find("rentalCost"); it != itemObject.end())
    {
        item->rentalCost = it.value().toString();
    }
    if (QJsonObject::Iterator it = itemObject.find("designer"); it != itemObject.end())
    {
        item->designer = it.value().toString();
    }
    if (QJsonObject::Iterator it = itemObject.find("damaged"); it != itemObject.end())
    {
        item->damaged = it.value().toBool();
    }
    if (QJsonObject::Iterator it = itemObject.find("notes"); it != itemObject.end())
    {
        item->notes = it.value().toString();
    }

    // costume only
    if (QJsonObject::Iterator it = itemObject.find("type"); it != itemObject.end())
    {
        item->type = it.value().toString();
    }
    if (QJsonObject::Iterator it = itemObject.find("color"); it != itemObject.end())
    {
        item->color = it.value().toString();
    }
    if (QJsonObject::Iterator it = itemObject.find("timePeriod"); it != itemObject.end())
    {
        item->timePeriod = it.value().toString();
    }
    if (QJsonObject::Iterator it = itemObject.find("pattern"); it != itemObject.end())
    {
        item->pattern = it.value().toString();
    }
    if (QJsonObject::Iterator it = itemObject.find("fabric"); it != itemObject.end())
    {
        item->fabric = it.value().toString();
    }
    if (QJsonObject::Iterator it = itemObject.find("texture"); it != itemObject.end())
    {
        item->texture = it.value().toString();
    }

    return item;
}


User* Catalouge::jsonObjToUser(QJsonObject& userObject)
{
    // creates new user with name, person, and uuid from json obj
    User* user = new User(userObject.find("name").value().toString(), userObject.find("person").value().toString(), QUuid::fromString(userObject.find("uuid").value().toString()) );

    // set this user for checking out
    checkOutUser = user;

    //QJsonArray jItemsArray = userObject.find("checkedOutItems").value().toArray(); // if not array, then empty, which is fine

    QVariantList itemsArray = userObject.find("checkedOutItems").value().toArray().toVariantList();
    QList<Item*> tmpItemList;
    for (const QVariant& var : std::as_const(itemsArray))
    {
        QUuid tmpUUID = QUuid::fromString(var.toString());
        if (!tmpUUID.isNull())
        {
            // uuid converted, search which item has this uuid
            bool foundItem = false;
            Item* tmpCorrectItem = nullptr;
            for (Item* item : items)
            {
                if (item->uuid == tmpUUID)
                {
                    if (foundItem)
                    {
                        qInfo() << "Catalouge::jsonObjToUser found two items with uuid " << tmpUUID.toString() << " for the user with uuid " << user->uuid;
                        qFatal("crashing violently");
                    }
                    tmpCorrectItem = item;
                    foundItem = true;
                }
            }
            if (foundItem && tmpCorrectItem != nullptr)
            {
                tmpItemList.append(tmpCorrectItem);
                emit tmpCorrectItem->checkingOutItem();
            }
            else
            {
                qInfo() << "Catalouge::jsonObjToUser has user " << user->uuid << " has an item uuid of " << tmpUUID.toString() << " but no item exists in itemsList";
            }
        }
    }




    // all checkout widgets are deleted
    //clearCheckOutScroll();

    /*if (QJsonObject::Iterator it = userObject.find("items"); it != userObject.end())
    {
        if(!it->isArray())
        {

        }
        QVariantList itemsList = it->toArray().toVariantList();
        for (const QVariant& itemVar: std::as_const(itemsList))
        {
            QString itemName = itemVar.toString();
            for(Item* currentItem: items) // can't detach pointer?
            {
                if (currentItem->name == itemName)
                {
                    // found pointer for the item being named
                    user->checkOutItem(currentItem);
                    currentItem->assignUser(user);
                }
            }
        }
    }*/
    checkOutUser = nullptr;
    return user;
}

void Catalouge::updateItemsJson()
{
    qInfo() << "Catalouge::updateItemsJson()";

    for (Item* item : std::as_const(items))
    {
        QJsonObject itemObject;

        // shared
        itemObject.insert("isProp", item->isProp);
        itemObject.insert("id", item->id);
        qInfo() << "saving uuid " << item->uuid.toString();
        itemObject.insert("uuid", item->uuid.toString());

       if ( ! ( item->name.isEmpty() ) )
        {
            itemObject.insert("name", item->name);
        }
        if ( ! ( item->location.isEmpty() ) )
        {
            itemObject.insert("location", item->location);
        }
        if (item->partOfSet)
        {
            itemObject.insert("partOfSet", true);
        }
        if ( ! ( item->partOfSetText.isEmpty() ) )
        {
            itemObject.insert("partOfSetText", item->partOfSetText);
        }
        if (item->multiples)
        {
            itemObject.insert("multiples", true);
        }
        if ( ! ( item->multiplesText.isEmpty() ) )
        {
            itemObject.insert("multiplesText", item->multiplesText);
        }

        if (item->handWash)
        {
            itemObject.insert("handWash", item->handWash);
        }
        if (item->dryClean)
        {
            itemObject.insert("dryClean", item->dryClean);
        }
        if (item->other)
        {
            itemObject.insert("other", item->other);
        }
        if (item->machine)
        {
            itemObject.insert("machine", item->machine);
        }
        if (item->spot)
        {
            itemObject.insert("spot", item->spot);
        }

        if ( ! ( item->replacementCost.isEmpty() ) )
        {
            itemObject.insert("replacementCost", item->replacementCost);
        }
        if ( ! ( item->rentalCost.isEmpty() ) )
        {
            itemObject.insert("rentalCost", item->rentalCost);
        }
        if ( ! ( item->designer.isEmpty() ) )
        {
            itemObject.insert("designer", item->designer);
        }
        if (item->damaged)
        {
            itemObject.insert("damaged", true);
        }
        if ( ! ( item->notes.isEmpty() ) )
        {
            itemObject.insert("notes", item->notes);
        }

        // costume only

        if ( ! ( item->type.isEmpty() ) )
        {
            itemObject.insert("type", item->type);
        }
        if ( ! ( item->color.isEmpty() ) )
        {
            itemObject.insert("color", item->color);
        }
        if ( ! ( item->timePeriod.isEmpty() ) )
        {
            itemObject.insert("timePeriod", item->timePeriod);
        }
        if ( ! ( item->pattern.isEmpty() ) )
        {
            itemObject.insert("pattern", item->pattern);
        }
        if ( ! ( item->fabric.isEmpty() ) )
        {
            itemObject.insert("fabric", item->fabric);
        }
        if ( ! ( item->texture.isEmpty() ) )
        {
            itemObject.insert("texture", item->texture);
        }


        QString fileName = item->uuid.toString();
        fileName.prepend("/");
        fileName.prepend(itemDirString);
        fileName.append(".json");
        qInfo() << "item named " << item->name << " saving json to " << fileName;

        QFile file(fileName);
        if(!file.open(QIODevice::WriteOnly | QIODevice::Text))
        {
            qInfo() << "\nCatalouge::updateItemsJson failed to open " << fileName << " for item named " << item->name;
            qFatal("crashing violently");
        }

        file.write(QJsonDocument(itemObject).toJson());
    }
}

void Catalouge::updateUsersJson()
{
    qInfo() << "updateUsersJson()";

    for(User* user: std::as_const(users))
    {
        QJsonObject userObject;

        userObject.insert("name", user->name);
        userObject.insert("person", user->person);
        userObject.insert("uuid", user->uuid.toString());

        // checked out items from item* to QUuid to QString into QList<QString> to QJsonArray
        QList<QString> uuidList;
        for (Item* item : std::as_const(user->itemList))
        {
            uuidList.append(item->uuid.toString());
        }
        userObject.insert("checkedOutItems", QJsonArray::fromStringList(uuidList));

        QString fileName = user->uuid.toString();
        fileName.prepend("/");
        fileName.prepend(userDirString);
        fileName.append(".json");
        qInfo() << "user named " << user->name << " saving json to " << fileName;

        QFile file(fileName);
        if(!file.open(QIODevice::WriteOnly | QIODevice::Text))
        {
            qInfo() << "\nCatalouge::updateUsersJson failed to open " << fileName << " for user named " << user->name;
            qFatal("crashing violently");
        }

        file.write(QJsonDocument(userObject).toJson());
    }
}

void Catalouge::deleteItem(Item* item)
{
    // delete widgets
    QList<QPointer<QWidget>> deleteItemWidgets = itemsWidgets.value(item);
    cleanQList(&deleteItemWidgets);
    for(QPointer<QWidget> widget : deleteItemWidgets)
    {
        widget->deleteLater();
    }
    // remove this item from the itemsWidgets hash
    itemsWidgets.remove(item);

    // purposfully expensivly remove this item from items qlist
    QList<Item*>::Iterator it = items.begin();
    while(it != items.end())
    {
        if (*it == item)
        {
            it = items.erase(it);
        }
        else
        {
            ++it;
        }
    }

    // remove from user's itemList
    if (item->checkOutTo != nullptr)
    {
        item->checkOutTo->removeItem(item);
        userUpdated(item->checkOutTo);
    }

    // remove json files for this item
    QString itemFilePath = QString(itemDirString).append("/").append(item->uuid.toString()).append(".json");
    QFile itemFile(itemFilePath);
    itemFile.remove();

    QString itemImagePath = QString(itemImagesDir).append("/").append(item->uuid.toString()).append(".png");
    itemFile.setFileName(itemImagePath);
    itemFile.remove();

    // not confident that it's ok to delete this item, but we will try and catch seg faults in testing
    delete item;
}

void Catalouge::deleteUser(User* user)
{
    //WARNING: do not run if user has items checked out

    // delete widgets
    QList<QPointer<QWidget>> deleteUserWidgets = usersWidgets.value(user);
    cleanQList(&deleteUserWidgets);
    for(QPointer<QWidget> widget : deleteUserWidgets)
    {
        widget->deleteLater();
    }
    // remove this item from the itemsWidgets hash
    usersWidgets.remove(user);

    // purposfully expensivly remove this item from items qlist
    QList<User*>::Iterator it = users.begin();
    while(it != users.end())
    {
        if (*it == user)
        {
            it = users.erase(it);
        }
        else
        {
            ++it;
        }
    }

    // remove json files for this item
    QString userFilePath = QString(userDirString).append("/").append(user->uuid.toString()).append(".json");
    QFile userFile(userFilePath);
    userFile.remove();

    // not confident that it's ok to delete this item, but we will try and catch seg faults in testing
    delete user;
    clearCheckOutUser();
}

void Catalouge::itemsSearchBoxEdited()
{
    anySearchBoxEdited(ui->searchInputItems->text(), ui->scrollItems);
    // QString currentText = ui->searchInputItems->text();
    // qint64 searchId = currentText.toInt();
    // qInfo() << "searchId = " << searchId;

    // for (Item* const item : std::as_const(items))
    // {
    //     QList<QPointer<QWidget>> visibleList = itemsWidgets.value(item);
    //     cleanQList(&visibleList);
    //     for (QPointer<QWidget> visibleWidget: visibleList) // uhhhh just don't detach? skill issue
    //     {
    //         if(visibleWidget != nullptr && visibleWidget->parentWidget() == ui->scrollItems->widget())
    //         {
    //             visibleWidget->setVisible(item->id == searchId | searchId == 0);
    //         }
    //     }
    // }
}

void Catalouge::itemsSearchButtonClicked()
{
    if (ui->searchInputItems->text() == "") return;
    // qInfo() << "itemssearchbox clicked";
    if (anySearchButtonClicked(ui->scrollItems))
    {
        ui->searchInputItems->clear();
    }
}

void Catalouge::usersSearchBoxEdited()
{
    anySearchBoxEdited(ui->searchInputUsers->text(), ui->scrollUsers);
}

void Catalouge::usersSearchButtonClicked()
{
    if (ui->searchInputUsers->text() == "") return;
    if (anySearchButtonClicked(ui->scrollUsers))
    {
        ui->searchInputUsers->clear();
    }
}

void Catalouge::checkOutSearchBoxEdited()
{
    qInfo() << checkOutUser;
    // do different things based on userChosen
    // if (checkOutUser == nullptr)
    // {
    //     qInfo() << "checkOutSearchBoxEdited, do nothing while checkOutUser == nullptr";
    //     return;
    // }

    anySearchBoxEdited(ui->searchInputOut->text(), ui->scrollOut);
    // QString currentText = ui->searchInputOut->text();
    // qint64 searchId = currentText.toInt();
    // qInfo() << "searchId = " << searchId;

    // for (Item* const item : std::as_const(items))
    // {
    //     QList<QPointer<QWidget>> visibleList = itemsWidgets.value(item);
    //     cleanQList(&visibleList);
    //     for (QPointer<QWidget> visibleWidget: visibleList) // uhhhh just don't detach? skill issue
    //     {
    //         if(visibleWidget != nullptr && visibleWidget->parentWidget() == ui->scrollOut->widget())
    //         {
    //             visibleWidget->setVisible(item->id == searchId | searchId == 0);
    //         }
    //     }
    // }
}

void Catalouge::checkOutSearchButtonClicked()
{
    if (ui->searchInputOut->text() == "") return;
    if (anySearchButtonClicked(ui->scrollOut))
    {
        ui->searchInputOut->clear();
    }

}

void Catalouge::checkInSearchBoxEdited()
{
    anySearchBoxEdited(ui->searchInputIn->text(), ui->scrollIn);
    // QString currentText = ui->searchInputIn->text().simplified();
    // qint64 searchId = currentText.toInt();
    // qInfo() << "searchId = " << searchId;

    // for (Item* const item : std::as_const(items))
    // {
    //     QList<QPointer<QWidget>> visibleList = itemsWidgets.value(item);
    //     cleanQList(&visibleList);
    //     for (QPointer<QWidget> visibleWidget: visibleList) // uhhhh just don't detach? skill issue
    //     {
    //         if(visibleWidget != nullptr && visibleWidget->parentWidget() == ui->scrollIn->widget())
    //         {
    //             QString idString = QString::number(item->id).simplified();
    //             // visibleWidget->setVisible(item->id == searchId || searchId == 0);
    //             visibleWidget->setVisible(currentText.isNull() || currentText.contains(idString, Qt::CaseInsensitive) || idString.contains(currentText, Qt::CaseInsensitive) || currentText.contains(item->name.simplified()) || item->name.simplified().contains(currentText));//||searchId == 0
    //         }
    //     }
    // }
}

void Catalouge::checkInSearchButtonClicked()
{
    if (ui->searchInputIn->text() == "") return;
    if (anySearchButtonClicked(ui->scrollIn))
    {
        ui->searchInputIn->clear();
    }
}

void Catalouge::anySearchBoxEdited(QString currentText, QScrollArea* scrollArea)
{
    // QString currentText = ui->searchInputIn->text().simplified();
    // qint64 searchId = currentText.toInt();
    // qInfo() << "searchId = " << searchId;

    for (Item* const item : std::as_const(items))
    {
        QList<QPointer<QWidget>> visibleList = itemsWidgets.value(item);
        cleanQList(&visibleList);
        for (QPointer<QWidget> visibleWidget: visibleList) // uhhhh just don't detach? skill issue
        {
            if(visibleWidget != nullptr && visibleWidget->parentWidget() == scrollArea->widget())
            {
                QString idString = QString::number(item->id).simplified();
                // visibleWidget->setVisible(item->id == searchId || searchId == 0);
                visibleWidget->setVisible(item->itemMatchSearch(currentText));
            }
        }
    }
    // do same for users
    for (User* const user : std::as_const(users))
    {
        QList<QPointer<QWidget>> visibleList = usersWidgets.value(user);
        cleanQList(&visibleList);
        for (QPointer<QWidget> visibleWidget: visibleList) // uhhhh just don't detach? skill issue
        {
            qInfo() << "eval user = " << user << " , name = " << user->name << " with widget " << visibleWidget << " , parentWidget = " << visibleWidget->parentWidget() << " , scrollArea-> widget = " << scrollArea->widget();
            if(visibleWidget != nullptr && visibleWidget->parentWidget() == scrollArea->widget())
            {
                // QString idString = QString::number(->id).simplified();
                // visibleWidget->setVisible(item->id == searchId || searchId == 0);
                // visibleWidget->setVisible(currentText.isNull() || currentText.contains(idString, Qt::CaseInsensitive) || idString.contains(currentText, Qt::CaseInsensitive) || currentText.contains(item->name.simplified()) || item->name.simplified().contains(currentText));//||searchId == 0
                visibleWidget->setVisible(currentText.isNull() || currentText.contains(user->name.simplified()) || user->name.simplified().contains(currentText));
            }
        }
    }
}

bool Catalouge::anySearchButtonClicked(QScrollArea* scrollArea)
{
    qInfo() << "anySearchButtonClicked, scrollArea = " << scrollArea;
    bool onlyOne = false;
    QList<QPushButton*> buttonList = scrollArea->widget()->findChildren<QPushButton*>();
    QPushButton* visibleWidget = nullptr;
    qInfo() << "widgetList = " << buttonList;
    for (QPushButton * const childWidget: buttonList)
    {
        qInfo() << "\n\nchildWidget = " << childWidget << " , isVisible = " << childWidget->isVisible() << " , name = " << childWidget->text();
        // QWidget* const childWidget = qobject_cast<QWidget* const>(childObject);
        if (childWidget == nullptr)
        {
            // darn
            qInfo() << "\n\n\n enter pressed, but childWidget == nullptr. childObject = " << childWidget << " , childObject name = " << childWidget->objectName();// << " , childWidget = " << childWidget;
            // qFatal("exiting");
            continue;

        }
        if (childWidget->isVisible())
        {
            if (onlyOne)
            {
                // there is not only one visible, oops
                qInfo() << "enter pressed, but more than 1 visible";
                return false;
            }
            else
            {
                onlyOne = true;
                visibleWidget = childWidget;
            }
        }

    }
    qInfo() << "visibleWidget = " << visibleWidget << " , onlyOne = " << onlyOne;
    if (visibleWidget == nullptr || !onlyOne)
    {
        // no only one was found
        qInfo() << "returning from enter pressed checkout";
        return false;
    }
    // only one, press button
    // QPushButton* const visibleButton = visibleWidget->findChild<QPushButton*>();
    emit visibleWidget->clicked();
    return true;
}

void Catalouge::openSettings()
{
    settingsDialog->open();
}

void Catalouge::applySettings()
{
    settingsDialog->saveSettings();

    // save settings before applying in case of crash

    QFile file(settingsJSONString);
    if(!file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        qInfo() << "\nCatalouge::applySettings failed to open " << settingsJSONString;
        qFatal("crashing violently");
    }
    QJsonObject settingsObject;
    settingsObject.insert("allowChangeDD", settings->allowChangeDD);
    if (settings->itemIconSizeH > 0 && settings->itemIconSizeV > 0)
    {
        settingsObject.insert("itemIconSizeH", settings->itemIconSizeH);
        settingsObject.insert("itemIconSizeV", settings->itemIconSizeV);
    }
    if (settings->itemIconAspectRatio >= 0 && settings->itemIconAspectRatio <= 2)
    {
        settingsObject.insert("itemIconAspectRatio", settings->itemIconAspectRatio);
    }
    qInfo() << "saving!!!!";
    file.write(QJsonDocument(settingsObject).toJson());

    // change behavior to match settings
    itemDialog->setAllowChangeDD(settings->allowChangeDD);
    updateItemIconSize();
}

void Catalouge::loadSettings()
{
    QFile settingsFile(settingsJSONString);
    if (!settingsFile.exists())
    {
        // do nothing
        return;
    }
    if(!(settingsFile.open(QIODevice::ReadOnly | QIODevice::Text)))
    {
        qInfo() << "Failed to open settingsFile";
        qFatal("crashing violently");
    }
    QByteArray settingsBytes = settingsFile.readAll();

    QJsonDocument settingsDoc = QJsonDocument::fromJson(settingsBytes);
    QJsonObject settingsObj = settingsDoc.object();
    if (settingsObj.empty())
    {
        // is broken
        return;
    }

    if (QJsonObject::Iterator it = settingsObj.find("allowChangeDD"); it != settingsObj.end())
    {
        settings->allowChangeDD = it.value().toBool();
    }
    if (QJsonObject::Iterator it = settingsObj.find("itemIconSizeH"); it != settingsObj.end())
    {
        settings->itemIconSizeH = it.value().toInt();
    }
    if (QJsonObject::Iterator it = settingsObj.find("itemIconSizeV"); it != settingsObj.end())
    {
        settings->itemIconSizeV = it.value().toInt();
    }
    if (settings->itemIconSizeV <= 0 || settings->itemIconSizeH <= 0)
    {
        // if itemIconSize is invalid (not positive or 0)
        settings->itemIconSizeH = 30;
        settings->itemIconSizeV = 30;
    }

    if (QJsonObject::Iterator it = settingsObj.find("itemIconAspectRatio"); it != settingsObj.end())
    {
        settings->itemIconAspectRatio = it.value().toInt();
    }
    if (settings->itemIconAspectRatio < 0 || settings->itemIconAspectRatio > 2)
    {
        settings->itemIconAspectRatio = Qt::KeepAspectRatio;
    }


    settingsDialog->loadSettings();
    itemDialog->setAllowChangeDD(settings->allowChangeDD);

    updateItemIconSize();

}

QWidget* Catalouge::itemCreateWidget(QWidget* parent, Item* item)
{
    // create pixmap for the button icon (only reason this is a catalouge func)
    QFileInfo imageFileInfo(QString(itemImagesDir).append("/").append(item->uuid.toString()).append(".png"));
    QImage imageImage(imageFileInfo.filePath());
    QPixmap imagePixmap;
    imagePixmap.convertFromImage(imageImage);

    imagePixmap = imagePixmap.scaled(itemIconSize, Qt::AspectRatioMode(settings->itemIconAspectRatio));

    return item->createWidget(parent, imagePixmap);//, false);
}

void Catalouge::updateItemIconSize()
{
    itemIconSize.scale(settings->itemIconSizeH, settings->itemIconSizeV, Qt::AspectRatioMode(settings->itemIconAspectRatio));
    qInfo() << "calling updateItemIconSize, h = " << settings->itemIconSizeH << " , v = " << settings->itemIconSizeV;
    for (Item* item : std::as_const(items))
    {
        QList<QPointer<QWidget>>* widgetsList = &(itemsWidgets.find(item).value());
        // rename items now
        cleanQList(widgetsList);
        for(QWidget* widget : std::as_const(*widgetsList))
        {
            qInfo() << "current item " << item->name;
            QFileInfo imageFileInfo(QString(itemImagesDir).append("/").append(item->uuid.toString()).append(".png"));
            QImage imageImage(imageFileInfo.filePath());
            QPixmap imagePixmap;
            imagePixmap.convertFromImage(imageImage);
            imagePixmap = imagePixmap.scaled(itemIconSize, Qt::AspectRatioMode(settings->itemIconAspectRatio));
            // widget->findChild<QLabel*>()->setPixmap(imagePixmap);
            // QLabel imageLabel(widget, )
            widget->findChild<QPushButton*>()->setText(item->name);
            widget->findChild<QPushButton*>()->setIconSize(imagePixmap.size());
            widget->findChild<QPushButton*>()->setIcon(imagePixmap);
        }

    }
}

void Catalouge::createCheckOutList(User* user)
{
    QString fileString = QFileDialog::getSaveFileName(userDialog, "Choose file to save checkout list to", QString("./%1.cvs").arg(user->getName()), "Comma Seperate Values (*.cvs)");//;, ".",)
    QFile file(fileString);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text ))
    {
        qInfo() << "Catalogue::createCheckOutList failed to open " << fileString;
        return;
    }
    QTextStream out(&file);
    out << "Checkout list for " << user->name << "\nItem,#ID,Replacement Cost\n";
    int totalReplacementCost = 0;
    for (Item* item: std::as_const<QList<Item*>>(user->itemList))
    {
        totalReplacementCost += item->replacementCost.toInt();
        out << item->name << "," << item->id << ",\"" << QLocale().toCurrencyString(item->replacementCost.toInt()) << "\"\n";
    }
    out << ",Total number of items: " << user->itemList.size() << ",\"Total Replacement Cost: " << QLocale().toCurrencyString(totalReplacementCost) << "\"";
    out.flush(); // shouldnt be needed, but do this before checking for success
    if(out.status() == QTextStream::Ok && file.exists())
    {
        QMessageBox::information(userDialog, "Success", "The CSV file was saved sucsefully.\nOpen in a spreadsheet application to view or print.");
    }
    else
    {
        QMessageBox::critical(userDialog, "Failure", "The CSV file was not saved successfully.\nPlease try again later, or select a different file name.");
    }
}




