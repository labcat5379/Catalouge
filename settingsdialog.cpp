#include "settingsdialog.h"
#include "ui_settingsdialog.h"

SettingsDialog::SettingsDialog(Settings* newSettings, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SettingsDialog) , settings(newSettings)
{
    ui->setupUi(this);
}

SettingsDialog::~SettingsDialog()
{
    delete ui;
}

void SettingsDialog::saveSettings()
{
    settings->allowChangeDD = ui->allowChangeDD->isChecked();
}

void SettingsDialog::discardSettings()
{
    ui->allowChangeDD->setChecked(settings->allowChangeDD);
}

void SettingsDialog::restoreDefaults()
{

}

void SettingsDialog::loadSettings()
{
    ui->allowChangeDD->setChecked(settings->allowChangeDD);
}