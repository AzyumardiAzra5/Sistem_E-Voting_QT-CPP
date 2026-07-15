#include "adminwindow.h"
#include "ui_adminwindow.h"

#include "logoutwindow.h"

#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QCoreApplication>

AdminWindow::AdminWindow(QWidget *parent)
    : QMainWindow(parent),
      ui(new Ui::AdminWindow)
{
    ui->setupUi(this);
    setWindowTitle("Admin Panel");

    loadKandidat();
    loadUser();
}

AdminWindow::~AdminWindow()
{
    delete ui;
}


void AdminWindow::loadKandidat()
{
    ui->tableWidget->setRowCount(0);

    QString path = QCoreApplication::applicationDirPath() + "/Data/kandidat.txt";
    QFile file(path);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return;

    QTextStream in(&file);
    int row = 0;

    while (!in.atEnd()) {
        QStringList data = in.readLine().split("|");
        if (data.size() != 2) continue;

        ui->tableWidget->insertRow(row);
        ui->tableWidget->setItem(row, 0, new QTableWidgetItem(data[0]));
        ui->tableWidget->setItem(row, 1, new QTableWidgetItem(data[1]));
        row++;
    }
}

void AdminWindow::simpanKandidat()
{
    QString path = QCoreApplication::applicationDirPath() + "/Data/kandidat.txt";
    QFile file(path);

    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return;

    QTextStream out(&file);
    for (int i = 0; i < ui->tableWidget->rowCount(); i++) {
        out << ui->tableWidget->item(i,0)->text()
            << "|" << ui->tableWidget->item(i,1)->text() << "\n";
    }
}

void AdminWindow::on_btnTambah_clicked()
{
    QString id = ui->lineId->text().trimmed();
    QString nama = ui->lineNama->text().trimmed();

    if (id.isEmpty() || nama.isEmpty()) {
        QMessageBox::warning(this, "Validasi", "ID dan Nama wajib diisi");
        return;
    }

    for (int i = 0; i < ui->tableWidget->rowCount(); i++) {
        if (ui->tableWidget->item(i,0)->text() == id) {
            QMessageBox::warning(this, "Validasi", "ID sudah digunakan");
            return;
        }
    }

    int row = ui->tableWidget->rowCount();
    ui->tableWidget->insertRow(row);
    ui->tableWidget->setItem(row, 0, new QTableWidgetItem(id));
    ui->tableWidget->setItem(row, 1, new QTableWidgetItem(nama));

    simpanKandidat();
}

void AdminWindow::on_btnEdit_clicked()
{
    int row = ui->tableWidget->currentRow();
    if (row < 0) return;

    ui->tableWidget->setItem(row, 0, new QTableWidgetItem(ui->lineId->text()));
    ui->tableWidget->setItem(row, 1, new QTableWidgetItem(ui->lineNama->text()));

    simpanKandidat();
}

void AdminWindow::on_btnHapus_clicked()
{
    int row = ui->tableWidget->currentRow();
    if (row < 0) return;

    ui->tableWidget->removeRow(row);
    simpanKandidat();
}


void AdminWindow::loadUser()
{
    ui->tableUser->setRowCount(0);

    QString path = QCoreApplication::applicationDirPath() + "/Data/users.txt";
    QFile file(path);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return;

    QTextStream in(&file);
    int row = 0;

    while (!in.atEnd()) {
        QStringList d = in.readLine().split("|");
        if (d.size() == 4 && d[2] == "pemilih") {
            ui->tableUser->insertRow(row);
            ui->tableUser->setItem(row, 0, new QTableWidgetItem(d[0]));
            ui->tableUser->setItem(row, 1, new QTableWidgetItem(d[2]));
            ui->tableUser->setItem(row, 2, new QTableWidgetItem(d[3]));
            row++;
        }
    }
}

void AdminWindow::updateStatusUser(const QString &username, const QString &status)
{
    QString path = QCoreApplication::applicationDirPath() + "/Data/users.txt";
    QFile file(path);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return;

    QStringList lines;
    QTextStream in(&file);

    while (!in.atEnd()) {
        QString line = in.readLine();
        QStringList d = line.split("|");
        if (d.size() == 4 && d[0] == username) {
            d[3] = status;
            line = d.join("|");
        }
        lines << line;
    }
    file.close();

    file.open(QIODevice::WriteOnly | QIODevice::Text);
    QTextStream out(&file);
    for (const QString &l : lines)
        out << l << "\n";
}

void AdminWindow::on_btnSetujui_clicked()
{
    int row = ui->tableUser->currentRow();
    if (row < 0) return;

    updateStatusUser(ui->tableUser->item(row,0)->text(), "approved");
    loadUser();
}

void AdminWindow::on_btnTolak_clicked()
{
    int row = ui->tableUser->currentRow();
    if (row < 0) return;

    updateStatusUser(ui->tableUser->item(row,0)->text(), "rejected");
    loadUser();
}


void AdminWindow::on_btnLogout_clicked()
{
    LogoutWindow *logout = new LogoutWindow(this);
    logout->show();
    this->hide();
}
