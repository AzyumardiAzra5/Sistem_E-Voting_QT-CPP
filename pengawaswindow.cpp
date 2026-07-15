#include "pengawaswindow.h"
#include "ui_pengawaswindow.h"
#include "logoutwindow.h"

#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QCoreApplication>

PengawasWindow::PengawasWindow(const QString &username, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::PengawasWindow)
    , m_username(username)
{
    ui->setupUi(this);
    setWindowTitle("Pengawas Pemilu");

   ui->tableHasil->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
   ui->tableHasil->horizontalHeader()->setStretchLastSection(false);

ui->tableCatatan->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
ui->tableCatatan->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);

ui->tableCatatan->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    loadHasilVoting();
    loadCatatan();
}


PengawasWindow::~PengawasWindow()
{
    delete ui;
}

// Hasil Voting
void PengawasWindow::loadHasilVoting()
{
    ui->tableHasil->setRowCount(0);

    QString path = QCoreApplication::applicationDirPath() + "/Data/voting.txt";
    QFile file(path);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return;

    QMap<QString, int> hasil;
    QTextStream in(&file);

    while (!in.atEnd()) {
        QStringList data = in.readLine().split("|");
        if (data.size() == 3)
            hasil[data[1]]++;
    }

    int row = 0;
    for (auto it = hasil.begin(); it != hasil.end(); ++it) {
        ui->tableHasil->insertRow(row);
        ui->tableHasil->setItem(row, 0, new QTableWidgetItem(it.key()));
        ui->tableHasil->setItem(row, 1, new QTableWidgetItem(QString::number(it.value())));
        row++;
    }
}

// Tombol Catatan
void PengawasWindow::loadCatatan()
{
    ui->tableCatatan->setRowCount(0);

    QString path = QCoreApplication::applicationDirPath() + "/Data/pengawasan.txt";
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return;

    QTextStream in(&file);
    int row = 0;

    while (!in.atEnd()) {
        QStringList data = in.readLine().split("|");
        if (data.size() != 2) continue;

        ui->tableCatatan->insertRow(row);
        ui->tableCatatan->setItem(row, 0, new QTableWidgetItem(data[0]));
        ui->tableCatatan->setItem(row, 1, new QTableWidgetItem(data[1]));
        row++;
    }
}

void PengawasWindow::simpanSemuaCatatan()
{
    QString path = QCoreApplication::applicationDirPath() + "/Data/pengawasan.txt";
    QFile file(path);

    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return;

    QTextStream out(&file);
    for (int i = 0; i < ui->tableCatatan->rowCount(); i++) {
        out << ui->tableCatatan->item(i,0)->text()
            << "|" << ui->tableCatatan->item(i,1)->text() << "\n";
    }
}

void PengawasWindow::on_btnSimpan_clicked()
{
    QString catatan = ui->textCatatan->toPlainText().trimmed();
    if (catatan.isEmpty()) {
        QMessageBox::warning(this, "Validasi", "Catatan tidak boleh kosong");
        return;
    }

    int row = ui->tableCatatan->rowCount();
    ui->tableCatatan->insertRow(row);
    ui->tableCatatan->setItem(row, 0, new QTableWidgetItem(m_username));
    ui->tableCatatan->setItem(row, 1, new QTableWidgetItem(catatan));

    simpanSemuaCatatan();
    ui->textCatatan->clear();
}

void PengawasWindow::on_btnEdit_clicked()
{
    int row = ui->tableCatatan->currentRow();
    if (row < 0) return;

    if (ui->tableCatatan->item(row,0)->text() != m_username) {
        QMessageBox::warning(this, "Akses Ditolak", "Hanya bisa edit catatan sendiri");
        return;
    }

    ui->tableCatatan->setItem(row, 1,
        new QTableWidgetItem(ui->textCatatan->toPlainText()));

    simpanSemuaCatatan();
}

void PengawasWindow::on_btnHapus_clicked()
{
    int row = ui->tableCatatan->currentRow();
    if (row < 0) return;

    if (ui->tableCatatan->item(row,0)->text() != m_username) {
        QMessageBox::warning(this, "Akses Ditolak", "Hanya bisa hapus catatan sendiri");
        return;
    }

    ui->tableCatatan->removeRow(row);
    simpanSemuaCatatan();
    ui->textCatatan->clear();
}

void PengawasWindow::on_tableCatatan_cellClicked(int row, int)
{
    ui->textCatatan->setPlainText(
        ui->tableCatatan->item(row,1)->text()
    );
}

// Logout
void PengawasWindow::on_btnLogout_clicked()
{
    LogoutWindow *out = new LogoutWindow(this);
    out->show();
    this->hide();
}
