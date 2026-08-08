#ifndef ITEMDIALOG_H
#define ITEMDIALOG_H

#include "item.h"
#include <QDialog>

namespace Ui {
class CostumeDialog;
}

class ItemDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ItemDialog(QWidget *parent = nullptr);
    ~ItemDialog();
    void newCostume();
    void newProp();
    void clear();
    void setItemData(Item* item);
    void setItemDir(QString newItemDir, QString newImagesDir) {itemDirString = newItemDir; itemImagesDir = newImagesDir;}
    void setCurrentItemIsProp(bool isProp);

    void keyPressEvent(QKeyEvent* event);

    void setAllowChangeDD(bool newAllowChangeDD) {allowChangeDD = newAllowChangeDD;}

signals:
    void sendNewItem(Item* newItem);
    void itemUpdated(Item* item);
    void deleteItem(Item* item);
    // void sendCostumeImage(Item* item, QString imageFile);

private slots:
    void on_buttonBox_accepted();

    void on_imageSelectButton_clicked();

    void on_deleteButton_clicked();

    void on_genIdButton_clicked();

private:
    void setDDSettings();
    Ui::CostumeDialog *ui;
    Item* currentItem;
    QString itemDirString;
    QString itemImagesDir;
    QFileInfo imageFileInfo;
    bool currentItemIsProp;
    bool allowChangeDD;
};

#endif // ITEMDIALOG_H
