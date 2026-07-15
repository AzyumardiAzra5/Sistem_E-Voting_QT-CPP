#include "loginwindow.h"
#include "ui_loginwindow.h"

#include "registerwindow.h"
#include "adminwindow.h"
#include "votewindow.h"
#include "pengawaswindow.h"

#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QCoreApplication>

LoginWindow::LoginWindow(const QString &role, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::LoginWindow)
    , m_role(role.toLower())
{
    ui->setupUi(this);
    setWindowTitle("Login - " + role.toUpper());
}

LoginWindow::~LoginWindow()
{
    delete ui;
}

bool LoginWindow::cekLogin(const QString &username, const QString &password)
{
    QString path = QCoreApplication::applicationDirPath() + "/Data/users.txt";
    QFile file(path);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Error", "File users.txt tidak ditemukan");
        return false;
    }

    QTextStream in(&file);

    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;

        QStringList data = line.split("|");
        if (data.size() != 4) continue;

        QString fileUser = data[0].trimmed();
        QString filePass = data[1].trimmed();
        QString fileRole = data[2].trimmed().toLower();
        QString status   = data[3].trimmed();

        if (fileUser == username &&
            filePass == password &&
            fileRole == m_role) {

            if (fileRole == "admin" || fileRole == "pengawas")
                return true;

            if (fileRole == "pemilih" && status == "approved")
                return true;

            QMessageBox::warning(this, "Login Ditolak", "Akun Anda belum aktif");
            return false;
        }
    }

    return false;
}

void LoginWindow::on_btnLogin_clicked()
{
    QString username = ui->lineUsername->text().trimmed();
    QString password = ui->linePassword->text().trimmed();

    if (username.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "Validasi", "Username dan Password wajib diisi");
        return;
    }

    if (!cekLogin(username, password)) {
        QMessageBox::warning(this, "Login", "Login gagal!");
        return;
    }

    QMessageBox::information(this, "Login", "Login berhasil!");

    if (m_role == "admin") {
        AdminWindow *admin = new AdminWindow();
        admin->show();
    }
    else if (m_role == "pemilih") {
        VoteWindow *vote = new VoteWindow(username);
        vote->show();
    }
    else if (m_role == "pengawas") {
        PengawasWindow *awas = new PengawasWindow(username);
        awas->show();
    }

    close();
}

void LoginWindow::on_btnRegister_clicked()
{
    RegisterWindow *reg = new RegisterWindow();
    reg->show();
    hide();
}
