#ifndef SETTINGSDIALOG_H
#define SETTINGSDIALOG_H

#include <QDialog>
// used in function declarations
#include "settings.h"

namespace Ui {
class SettingsDialog;
}

class SettingsDialog : public QDialog
{
    Q_OBJECT

// signals:

public:
    explicit SettingsDialog(Settings* newSettings, QWidget *parent = nullptr);
    void saveSettings();
    void restoreDefaults();
    ~SettingsDialog();

public slots:
    void loadSettings();

private slots:
    void iconSizeSpinChanged();

private:
    Ui::SettingsDialog *ui;
    Settings* settings;
};

#endif // SETTINGSDIALOG_H
