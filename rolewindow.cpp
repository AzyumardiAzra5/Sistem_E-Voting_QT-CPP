#include "rolewindow.h"
#include "ui_rolewindow.h"
#include "loginwindow.h"

RoleWindow::RoleWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::RoleWindow)
{
    ui->setupUi(this);
    setWindowTitle("Pemilu Digital - Pilih Role");
}

RoleWindow::~RoleWindow()
{
    delete ui;
}

void RoleWindow::openLogin(const QString &role)
{
    LoginWindow *login = new LoginWindow(role);
    login->show();
    this->close();
}

void RoleWindow::on_btnAdmin_clicked()
{
    openLogin("Admin");
}

void RoleWindow::on_btnPemilih_clicked()
{
    openLogin("Pemilih");
}

void RoleWindow::on_btnPengawas_clicked()
{
    openLogin("Pengawas");
}
