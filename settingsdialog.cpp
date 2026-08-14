#include "settingsdialog.h"
#include "ui_settingsdialog.h"

SettingsDialog::SettingsDialog(Settings* newSettings, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SettingsDialog) , settings(newSettings)
{
    ui->setupUi(this);
    // connect icon size change spin box
    //QObject::connect(settingsDialog, &QDialog::accepted, this, &Catalouge::applySettings);
    QObject::connect(ui->iconSizeSpinH, &QSpinBox::valueChanged, this, &SettingsDialog::iconSizeSpinChanged);
    QObject::connect(ui->iconSizeSpinV, &QSpinBox::valueChanged, this, &SettingsDialog::iconSizeSpinChanged);

    // set icon size button icon
    // create pixmap for the button icon (only reason this is a catalouge func)
    //QFileInfo imageFileInfo(QString(itemImagesDir).append("/").append(item->uuid.toString()).append(".png"));
    QImage imageImage(":/images/testingPixel.png");
    QPixmap imagePixmap;
    imagePixmap.convertFromImage(imageImage);
    imagePixmap = imagePixmap.scaled(QSize(30,30), Qt::IgnoreAspectRatio);
    ui->iconSizeButton->setIcon(imagePixmap);

    // discard settings
    QObject::connect(this, &QDialog::rejected, this, &SettingsDialog::loadSettings);
}

SettingsDialog::~SettingsDialog()
{
    delete ui;
}

void SettingsDialog::saveSettings()
{
    settings->allowChangeDD = ui->allowChangeDD->isChecked();
    settings->itemIconSizeH = ui->iconSizeSpinH->value();
    settings->itemIconSizeV = ui->iconSizeSpinV->value();

    // get int from radio button
    if (ui->iconAspectRadioIgnore->isChecked())
    {
        settings->itemIconAspectRatio = Qt::IgnoreAspectRatio;
    }
    else if (ui->iconAspectRadioKeep->isChecked())
    {
        settings->itemIconAspectRatio = Qt::KeepAspectRatio;
    }
    else if (ui->iconAspectRadioExpand->isChecked())
    {
        settings->itemIconAspectRatio = Qt::KeepAspectRatioByExpanding;
    }
    else
    {
        qInfo() << "SettingsDialog::saveSettings failed to find a checked radio button for AR, settings to default Qt::Keep";
        settings->itemIconAspectRatio = Qt::KeepAspectRatio;
    }
}

void SettingsDialog::restoreDefaults()
{

}

void SettingsDialog::loadSettings()
{
    ui->allowChangeDD->setChecked(settings->allowChangeDD);
    ui->iconSizeSpinH->setValue(settings->itemIconSizeH);
    ui->iconSizeSpinV->setValue(settings->itemIconSizeV);

    switch (settings->itemIconAspectRatio)
    {
    case Qt::IgnoreAspectRatio:
        ui->iconAspectRadioIgnore->setChecked(true);
        break;
    case Qt::KeepAspectRatio:
        ui->iconAspectRadioKeep->setChecked(true);
        break;
    case Qt::KeepAspectRatioByExpanding:
        ui->iconAspectRadioExpand->setChecked(true);
        break;
    default:
        ui->iconAspectRadioKeep->setChecked(true);
    }

    iconSizeSpinChanged();
}

void SettingsDialog::iconSizeSpinChanged()
{
    qInfo() << "spin h set to " << ui->iconSizeSpinH->value() << " , spin v set to " << ui->iconSizeSpinV->value();
    // QIcon oldIcon = ui->iconSizeButton->icon();
    // QPixmap newPixmap = oldIcon.pixmap(ui->iconSizeButton->iconSize());
    // QSize newSize = QSize(ui->iconSizeSpinH->value(), ui->iconSizeSpinV->value());
    QImage imageImage(":/images/testingPixel.png");
    QPixmap imagePixmap;
    imagePixmap.convertFromImage(imageImage);
    QSize newSize(ui->iconSizeSpinH->value(), ui->iconSizeSpinV->value());
    imagePixmap = imagePixmap.scaled(newSize, Qt::IgnoreAspectRatio);
    ui->iconSizeButton->setIconSize(newSize);
    ui->iconSizeButton->setIcon(imagePixmap);
    // ui->iconSizeButton->
    // ui->iconSizeButton->setIconSize(QSize(ui->iconSizeSpinH->value(), ui->iconSizeSpinV->value()));
}