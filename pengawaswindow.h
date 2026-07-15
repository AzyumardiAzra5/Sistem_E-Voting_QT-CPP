#ifndef PENGAWASWINDOW_H
#define PENGAWASWINDOW_H

#include <QMainWindow>

namespace Ui {
class PengawasWindow;
}

class PengawasWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit PengawasWindow(const QString &username, QWidget *parent = nullptr);
    ~PengawasWindow();

private slots:
    void on_btnSimpan_clicked();
    void on_btnEdit_clicked();
    void on_btnHapus_clicked();
    void on_tableCatatan_cellClicked(int row, int column);
    void on_btnLogout_clicked();

private:
    Ui::PengawasWindow *ui;
    QString m_username;

    void loadHasilVoting();
    void loadCatatan();
    void simpanSemuaCatatan();
};

#endif // PENGAWASWINDOW_H
