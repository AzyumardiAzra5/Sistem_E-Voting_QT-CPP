#ifndef ADMINWINDOW_H
#define ADMINWINDOW_H

#include <QMainWindow>

namespace Ui {
class AdminWindow;
}

class AdminWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit AdminWindow(QWidget *parent = nullptr);
    ~AdminWindow();

private slots:
    // Kandidat
    void on_btnTambah_clicked();
    void on_btnEdit_clicked();
    void on_btnHapus_clicked();

    // Validasi Pemilih
    void on_btnSetujui_clicked();
    void on_btnTolak_clicked();

    //Logout
    void on_btnLogout_clicked();

private:
    Ui::AdminWindow *ui;

    // Kandidat
    void loadKandidat();
    void simpanKandidat();

    // Pemilih
    void loadUser();
    void updateStatusUser(const QString &username, const QString &status);
};

#endif 
