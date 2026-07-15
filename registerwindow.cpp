#include "registerwindow.h"
#include "ui_registerwindow.h"

#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QCoreApplication>

RegisterWindow::RegisterWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::RegisterWindow)
{
    ui->setupUi(this);
    setWindowTitle("Aktivasi Akun Pemilih");
}

RegisterWindow::~RegisterWindow()
{
    delete ui;
}

bool RegisterWindow::simpanUser(const QString &username,
                                const QString &password)
{
    QString filePath =
        QCoreApplication::applicationDirPath() + "/Data/users.txt";

    QFile file(filePath);
    if (!file.open(QIODevice::Append | QIODevice::Text))
        return false;

    QTextStream out(&file);

    // ROLE LANGSUNG PEMILIH + STATUS PENDING
    out << username << "|"
        << password << "|"
        << "pemilih"
        << "|pending\n";

    return true;
}

void RegisterWindow::on_btnRegister_clicked()
{
    QString username = ui->lineUsername->text().trimmed();
    QString password = ui->linePassword->text().trimmed();

    if (username.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(
            this,
            "Validasi",
            "Username dan Password wajib diisi"
        );
        return;
    }

    if (simpanUser(username, password)) {
        QMessageBox::information(
            this,
            "Sukses",
            "Akun sedang di aktivasi!\nSilahkan hubungi panitia."
        );
        close();
    } else {
        QMessageBox::critical(
            this,
            "Error",
            "Gagal menyimpan data pengguna"
        );
    }
}
