#include "userdialog.h"
#include "ui_userdialog.h"
#include "user.h"

UserDialog::UserDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::UserDialog)
{
    ui->setupUi(this);

    currentUser = nullptr;
}

UserDialog::~UserDialog()
{
    delete ui;
}

void UserDialog::clear()
{
    qInfo() << "UserDialog::clear()";
    currentUser = nullptr;

    ui->nameEdit->clear();
    ui->personEdit->clear();

}

void UserDialog::setUserData(User* user)
{
    clear();
    currentUser = user;

    ui->nameEdit->setText(user->name);
    ui->personEdit->setText(user->person);

    open();
}

void UserDialog::on_buttonBox_accepted()
{
    if (currentUser == nullptr)
    {
        // make new user
        currentUser = new User(ui->nameEdit->text(), ui->personEdit->text());
        emit sendNewUser(currentUser);
    }
    else
    {
        currentUser->name = ui->nameEdit->text();
        currentUser->person = ui->personEdit->text();
    }

    // add optional info from ui->what->text() into currentUser->what

    emit userUpdated(currentUser);
}

void UserDialog::on_deleteButton_clicked()
{
    if (!currentUser->itemList.isEmpty())
    {
        // don't allow deletion
        QMessageBox::critical(this, "Catalouge", "This user has items checked out. Check in these items before deleting this user.");
        return;
    }
    QMessageBox::StandardButton deletionAnswer = QMessageBox::warning(this, "Catalouge", "Are you sure you want to delete this user?\nThis action cannot be undone.", QMessageBox::Discard | QMessageBox::Cancel, QMessageBox::Cancel);
    if (deletionAnswer != QMessageBox::Discard)
    {
        // don't delete
        return;
    }
    if (currentUser == nullptr)
    {
        // we are creating a new item, so no json files have been made
        // close the dialog and pretend it was rejected
        done(QDialog::Rejected);
        return;
    }
    // currentItem is not nullptr, so the item needs to be both deleted from ram and from disk
    emit deleteUser(currentUser);
    currentUser = nullptr;
    done(QDialog::Rejected);
}

void UserDialog::on_checkOutListButton_clicked()
{
    if (currentUser == nullptr)
    {
        // creating new user, dont allow
        QMessageBox::information(this, "Catalouge", "This user does not exist yet, and has no items checked out.\nSave this user and check out items before creating a checkout list.");
        return;
    }
    emit createCheckOutList(currentUser);
}