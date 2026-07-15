#ifndef ROLEWINDOW_H
#define ROLEWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class RoleWindow; }
QT_END_NAMESPACE

class RoleWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit RoleWindow(QWidget *parent = nullptr);
    ~RoleWindow();

private slots:
    void on_btnAdmin_clicked();
    void on_btnPemilih_clicked();
    void on_btnPengawas_clicked();

private:
    Ui::RoleWindow *ui;
    void openLogin(const QString &role);
};

#endif