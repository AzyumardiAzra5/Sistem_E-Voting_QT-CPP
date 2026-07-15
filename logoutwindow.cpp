#include "logoutwindow.h"
#include "ui_logoutwindow.h"

#include "rolewindow.h"

LogoutWindow::LogoutWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::LogoutWindow)
{
    ui->setupUi(this);
    setWindowTitle("Logout");
}

LogoutWindow::~LogoutWindow()
{
    delete ui;
}

void LogoutWindow::on_btnYa_clicked()
{
    RoleWindow *role = new RoleWindow();
    role->show();

    this->close();
}

void LogoutWindow::on_btnTidak_clicked()
{
    this->close();
}
