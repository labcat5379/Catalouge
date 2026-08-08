#include "itemDialog.h"
#include "ui_itemDialog.h"

// used for getting the name of user and item is checked out to
#include "user.h"

ItemDialog::ItemDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::CostumeDialog)
{
    ui->setupUi(this);

    currentItem = nullptr;
    allowChangeDD = false;
}

ItemDialog::~ItemDialog()
{
    delete ui;
}

void ItemDialog::clear()
{
    setDDSettings();
    qInfo() << "ItemDialog::clear()";
    currentItem = nullptr;

    ui->imageLabel->setText("Image placeholder");

    // shared

    ui->nameEdit->clear();

    ui->idEdit->clear();

    ui->locationEdit->clear();
    ui->partSetCB->setChecked(false);
    ui->partSetEdit->clear();
    ui->multiplesCB->setChecked(false);
    ui->multiplesEdit->clear();

    ui->hwashCB->setChecked(false);
    ui->drycleanCB->setChecked(false);
    ui->cleanOtherCB->setChecked(false);
    ui->machineCB->setChecked(false);
    ui->spotCB->setChecked(false);

    ui->replaceCostEdit->clear();
    ui->rentalCostEdit->clear();
    ui->designerEdit->clear();
    ui->damagedCB->setChecked(false);
    ui->notesText->clear();

    // costume required
    ui->typeDD->clearEditText();
    ui->colorDD->clearEditText();

    // costume

    ui->timeDD->clearEditText();
    ui->patternDD->clearEditText();
    ui->fabricDD->clearEditText();
    ui->textureDD->clearEditText();

    // set DD's to empty string (index 0)


    // set if allowChangeDD
    ui->typeDD->setCurrentIndex(0);
    ui->colorDD->setCurrentIndex(0);
    ui->timeDD->setCurrentIndex(0);
    ui->patternDD->setCurrentIndex(0);
    ui->fabricDD->setCurrentIndex(0);
    ui->textureDD->setCurrentIndex(0);

    ui->checkOutUserLabel->setText("Not Checked Out");

    ui->imageLabel->clear();
    ui->imageLabel->setText("Image placeholder");

    imageFileInfo.setFile("");
}

void ItemDialog::setItemData(Item* item)
{
    clear();
    setDDSettings();

    // qInfo() << "setting item data for " << item;
    currentItem = item;

    // set field visibilities and logic
    setCurrentItemIsProp(item->isProp);

    // shared
    ui->nameEdit->setText(item->name);

    ui->idEdit->setText(QString::number(item->id));

    ui->locationEdit->setText(item->location);
    ui->partSetCB->setChecked(item->partOfSet);
    ui->partSetEdit->setText(item->partOfSetText);
    ui->multiplesCB->setChecked(item->multiples);
    ui->multiplesEdit->setText(item->multiplesText);

    ui->hwashCB->setChecked(item->handWash);
    ui->drycleanCB->setChecked(item->dryClean);
    ui->cleanOtherCB->setChecked(item->other);
    ui->machineCB->setChecked(item->machine);
    ui->spotCB->setChecked(item->spot);

    ui->replaceCostEdit->setText(item->replacementCost);
    ui->rentalCostEdit->setText(item->rentalCost);
    ui->designerEdit->setText(item->designer);
    ui->damagedCB->setChecked(item->damaged);
    ui->notesText->setPlainText(item->notes);

    // costume required
    // ui->typeDD->clearEditText();
    // ui->colorDD->clearEditText();
    Item::ddAddItem(ui->typeDD, item->type);
    Item::ddAddItem(ui->colorDD, item->color);
    // costume

    // ui->timeDD->clearEditText();
    // ui->patternDD->clearEditText();
    // ui->fabricDD->clearEditText();
    // ui->textureDD->clearEditText();
    Item::ddAddItem(ui->timeDD, item->timePeriod);
    Item::ddAddItem(ui->patternDD, item->pattern);
    Item::ddAddItem(ui->fabricDD, item->fabric);
    Item::ddAddItem(ui->textureDD, item->texture);
    if (item->checkOutTo == nullptr)
    {
        ui->checkOutUserLabel->setText("Not Checked Out");
    }
    else
    {
        ui->checkOutUserLabel->setText(QString("Checked Out To %1").arg(item->checkOutTo->getName()));
    }

    // show image (if available)
    QFileInfo imageFileInfo(QString(itemImagesDir).append("/").append(currentItem->uuid.toString()).append(".png"));
    QImage imageImage(imageFileInfo.filePath());
    QPixmap imagePixmap;
    imagePixmap.convertFromImage(imageImage);
    ui->imageLabel->setPixmap(imagePixmap);
    // open
    open();
}

void ItemDialog::on_buttonBox_accepted()
{
    // Item* newItem = new Item(ui->nameEdit->text(), false);
    if (currentItem == nullptr)
    {
        // make new item
        currentItem = new Item(ui->nameEdit->text(), currentItemIsProp);
        // adds new costume (item) to catalouge
        emit sendNewItem(currentItem);
    }
    // put data in currentItem
    currentItem->id = ui->idEdit->text().toInt();

    // shared
    currentItem->name = ui->nameEdit->text();

    currentItem->location = ui->locationEdit->text();
    currentItem->partOfSet = ui->partSetCB->isChecked();
    currentItem->partOfSetText = ui->partSetEdit->text();
    currentItem->multiples = ui->multiplesCB->isChecked();
    currentItem->multiplesText = ui->multiplesEdit->text();

    currentItem->handWash = ui->hwashCB->isChecked();
    currentItem-> dryClean= ui->drycleanCB->isChecked();
    currentItem-> other = ui->cleanOtherCB->isChecked();
    currentItem-> machine = ui->machineCB->isChecked();
    currentItem-> spot = ui->spotCB->isChecked();

    currentItem->replacementCost = ui->replaceCostEdit->text();
    currentItem->rentalCost = ui->rentalCostEdit->text();
    currentItem->designer = ui->designerEdit->text();
    currentItem->damaged = ui->damagedCB->isChecked();
    currentItem->notes = ui->notesText->toPlainText();

    // costume requried (TODO make sure that's implemented)

    currentItem->type = ui->typeDD->currentText();
    currentItem->color = ui->colorDD->currentText();

    // costume
    currentItem->timePeriod = ui->timeDD->currentText();
    currentItem->pattern = ui->patternDD->currentText();
    currentItem->fabric = ui->fabricDD->currentText();
    currentItem->texture = ui->textureDD->currentText();

    // edit the item widget
    // currentItem->butt->setText(currentItem->name);

    // do image stuff
    // copy imageFile to itemImagesDir
    if (imageFileInfo.isFile() && QImageReader::supportedImageFormats().contains(imageFileInfo.suffix().toLower() ) )// && imageFile.)
    {
        // imageFile exists and has correct extension
        // QFile imageFile(imageFileInfo.filePath());
        QFileInfo imageDestinationInfo(QString(itemImagesDir).append("/").append(currentItem->uuid.toString()).append(".png"));
        if (imageDestinationInfo.exists())
        {
            // replaceing old image
            // qFatal("CostumeDialog::on_buttonBox_accepted() replaceing old image, but i didnt do this yet");
            QMessageBox::StandardButton replacementAnswer = QMessageBox::question(this, "Replace image", "Replace the image for this item? The rest of the information has already been saved.");
            if (replacementAnswer == QMessageBox::Yes)
            {
                // replace this image
                qInfo() << "replace image";
                QImage imageSource(imageFileInfo.filePath());
                imageSource.save(imageDestinationInfo.filePath());
            }

            else if (replacementAnswer == QMessageBox::No)
            {
                // don't replace this image
                qInfo() << "no replace image";
            }
            else
            {
                // other button is returned
                qInfo() << "ItemDialog::buttonBox_accepted() question() returned weird answer = " << replacementAnswer;
            }

        }
        else
        {
            // entering new image
            // QFile imageFile(oldImageFileInfo.filePath());
            // imageFile.remove();
            // QFile imageFile(imageFileInfo.filePath());
            // imageFile.copy(oldImageFileInfo.filePath());
            QImage imageImage(imageFileInfo.filePath());
            if (imageImage.isNull())
            {
                qFatal("ItemDialog::buttonbox_accpeted() imageImage.isNull() true");
            }
            imageImage.save(imageDestinationInfo.filePath());
        }
    }
    else
    {
        qInfo() << "ItemDialog::on_buttonBox_accepted() has imageFileInfo.isFile = " << imageFileInfo.isFile() << " and imageFileInfo.suffix() = " << imageFileInfo.suffix();
    }

    // edit all widgets associated with this item, but thats hard to do in the dialog, so make catalouge do it
    emit itemUpdated(currentItem);
}

void ItemDialog::on_imageSelectButton_clicked()
{
    // select button
    QString imagePath = QFileDialog::getOpenFileName(this, "Choose image file", "", "Images (*.png *.jpeg)");
    qInfo() << "\n\n\n choosing image path: " << imagePath;

    imageFileInfo.setFile(imagePath);
    // imageFile.setFileName(imagePath);

    // display image in the label
    QImage imageImage;
    if (!imageImage.load(imagePath))
    {
        qInfo() << "failed to load image, returning ItemDialog::imageSelectButton";
        imagePath = "";
        return;
    }
    qInfo() << "loaded image correctly";
    QPixmap imagePixmap;

    if(!imagePixmap.convertFromImage(imageImage))
    {
        qInfo() << "failed to convert imageImage to imagePixmap, reutrning ItemDialog::imageSelectButton";
        imagePath = "";
        return;
    }

    ui->imageLabel->setPixmap(imagePixmap);

    // QFile imageFile(imagePath);
    // if(!imageFile.exists())
    // {
    //     qInfo() << "Catalouge::acceptItemImage has imagePath = " << imagePath << " but imageFile not exist";
    //     return;
    // }

    // //imageFile exists, make sure copy location doesn't

    // QFile oldImageFile(QString(itemImagesDir).append())

}


void ItemDialog::on_deleteButton_clicked()
{
    QMessageBox::StandardButton deletionAnswer = QMessageBox::warning(this, "Catalouge", "Are you sure you want to delete this item?\nThis action cannot be undone.", QMessageBox::Discard | QMessageBox::Cancel, QMessageBox::Cancel);
    if (deletionAnswer != QMessageBox::Discard)
    {
        // don't delete
        return;
    }
    if (currentItem == nullptr)
    {
        // we are creating a new item, so no json files have been made
        // close the dialog and pretend it was rejected
        done(QDialog::Rejected);
        return;
    }
    // currentItem is not nullptr, so the item needs to be both deleted from ram and from disk
    emit deleteItem(currentItem);
    currentItem = nullptr;
    done(QDialog::Rejected);
}

void ItemDialog::newCostume()
{
    setCurrentItemIsProp(false);
    clear();
    exec();
}

void ItemDialog::newProp()
{
    setCurrentItemIsProp(true);
    clear();
    exec();
}

void ItemDialog::setCurrentItemIsProp(bool newIsProp)
{
    currentItemIsProp = newIsProp;
    QFormLayout* rightForm = ui->rightForm;
    rightForm->setRowVisible(ui->sizeLabel, !newIsProp);
    rightForm->setRowVisible(ui->typeLabel, !newIsProp);
    rightForm->setRowVisible(ui->timeLabel, !newIsProp);
    rightForm->setRowVisible(ui->colorLabel, !newIsProp);
    rightForm->setRowVisible(ui->patternLabel, !newIsProp);
    rightForm->setRowVisible(ui->fabricLabel, !newIsProp);
    rightForm->setRowVisible(ui->textureLabel, !newIsProp);
    rightForm->setRowVisible(ui->cleaningLabel, !newIsProp);
}

void ItemDialog::keyPressEvent(QKeyEvent* event)
{
    if (event->key() == Qt::Key_Enter || event->key() == Qt::Key_Return)
    {
        qInfo() << "enter in item dialog was pressed, ignore!";
        return;
    }
    QDialog::keyPressEvent(event);
}

void ItemDialog::on_genIdButton_clicked()
{
    // ui->idEdit->setText();
}

void ItemDialog::setDDSettings()
{
    // set if allowChangeDD
    ui->typeDD->setEditable(allowChangeDD);
    ui->colorDD->setEditable(allowChangeDD);
    ui->timeDD->setEditable(allowChangeDD);
    ui->patternDD->setEditable(allowChangeDD);
    ui->fabricDD->setEditable(allowChangeDD);
    ui->textureDD->setEditable(allowChangeDD);
}
