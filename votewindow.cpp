#include "votewindow.h"
#include "ui_votewindow.h"
#include "logoutwindow.h"

#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QCoreApplication>
#include <QRadioButton>
#include <QScreen>
#include <QGuiApplication>

VoteWindow::VoteWindow(const QString &username, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::VoteWindow)
    , m_username(username)
{
    ui->setupUi(this);
    setWindowTitle("Pemilih - Voting");

    centerWindow();

    groupKandidat = new QButtonGroup(this);
    groupKandidat->setExclusive(true);

    // Cek Sudah Vote
    if (sudahVote()) {
        QMessageBox msg(this);
        msg.setWindowTitle("Info");
        msg.setIcon(QMessageBox::Information);
        msg.setText("Anda sudah melakukan voting.");
        msg.setStandardButtons(QMessageBox::Ok);
        msg.setWindowModality(Qt::WindowModal);
        msg.exec();

        ui->btnVote->setEnabled(false);
    } else {
        loadKandidat();
    }

    connect(ui->btnLogout, &QPushButton::clicked,
            this, &VoteWindow::on_btnLogout_clicked);
}

VoteWindow::~VoteWindow()
{
    delete ui;
}

void VoteWindow::centerWindow()
{
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect screenGeometry = screen->availableGeometry();
    move(screenGeometry.center() - rect().center());
}

// Mengecek Sudah Vote
bool VoteWindow::sudahVote()
{
    QString path = QCoreApplication::applicationDirPath() + "/Data/voting.txt";
    QFile file(path);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return false;

    QTextStream in(&file);
    while (!in.atEnd()) {
        QStringList data = in.readLine().split("|");
        if (data.size() > 0 && data[0] == m_username) {
            return true;
        }
    }
    return false;
}

// Muat Kandidat
void VoteWindow::loadKandidat()
{
    QMap<QString, QString> kelas;
    QMap<QString, QString> visi;
    QMap<QString, QString> misi;

    kelas["01"] = "XII Broadcasting Pertelevisian 1";
    visi["01"]  = "Mewujudkan kepemimpinan yang adil dan bertanggung jawab";
    misi["01"]  = "1. Disiplin\n2. Transparansi\n3. Kepedulian";

    kelas["02"] = "XII Rekayasa Perangkat Lunak 2";
    visi["02"]  = "Membangun lingkungan sekolah yang aktif dan berprestasi";
    misi["02"]  = "1. Inovasi\n2. Kerja sama\n3. Prestasi";

    QString path = QCoreApplication::applicationDirPath() + "/Data/kandidat.txt";
    QFile file(path);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Error", "File kandidat tidak ditemukan");
        return;
    }

    QTextStream in(&file);
    int index = 0;

    while (!in.atEnd()) {
        QStringList data = in.readLine().split("|");
        if (data.size() != 2) continue;

        QString id   = data[0].trimmed();
        QString nama = data[1].trimmed();

        QFrame *card = new QFrame(this);
        card->setStyleSheet(
            "QFrame {"
            "background-color: #12263a;"
            "border-radius: 10px;"
            "padding: 12px;"
            "}"
        );

        QVBoxLayout *cardLayout = new QVBoxLayout(card);

        QRadioButton *radio = new QRadioButton(nama, card);
        radio->setProperty("id_kandidat", id);
        groupKandidat->addButton(radio);

        QLabel *detail = new QLabel(
            "Kelas: " + kelas.value(id, "-") +
            "\nVisi: " + visi.value(id, "-") +
            "\nMisi:\n" + misi.value(id, "-"),
            card
        );
        detail->setWordWrap(true);
        detail->setStyleSheet("color: #e0e0e0; font-size: 12px;");

        cardLayout->addWidget(radio);
        cardLayout->addWidget(detail);

        int row = index / 2;
        int col = index % 2;

        ui->gridLayoutKandidat->addWidget(card, row, col);
        index++;
    }
}



// Tombol Vote
void VoteWindow::on_btnVote_clicked()
{
    QAbstractButton *checked = groupKandidat->checkedButton();
    if (!checked) {
        QMessageBox::warning(this, "Validasi", "Pilih satu kandidat");
        return;
    }

    QString idKandidat = checked->property("id_kandidat").toString();
    QString path = QCoreApplication::applicationDirPath() + "/Data/voting.txt";

    QFile file(path);
    if (!file.open(QIODevice::Append | QIODevice::Text)) {
        QMessageBox::critical(this, "Error", "Gagal menyimpan voting");
        return;
    }

    QTextStream out(&file);
    out << m_username << "|" << idKandidat << "|P2026\n";

    QMessageBox::information(this, "Sukses", "Terima kasih, voting berhasil!");
    ui->btnVote->setEnabled(false);
}

// Logout
void VoteWindow::on_btnLogout_clicked()
{
    LogoutWindow *logout = new LogoutWindow(this);
    logout->show();
    this->hide();
}
