#ifndef USERDIALOG_H
#define USERDIALOG_H
#include "user.h"
#include <QDialog>

namespace Ui {
class UserDialog;
}

class UserDialog : public QDialog
{
    Q_OBJECT

public:
    explicit UserDialog(QWidget *parent = nullptr);
    ~UserDialog();
    void clear();
    void setUserData(User* user);


signals:
    void sendNewUser(User* newUser);
    void userUpdated(User* user);
    void deleteUser(User* user);
    void createCheckOutList(User* user);

private slots:
    void on_buttonBox_accepted();


    void on_deleteButton_clicked();

    void on_checkOutListButton_clicked();

private:
    Ui::UserDialog *ui;
    User* currentUser;
};

#endif // USERDIALOG_H
