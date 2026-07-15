#ifndef LOGOUTWINDOW_H
#define LOGOUTWINDOW_H

#include <QMainWindow>

namespace Ui {
class LogoutWindow;
}

class LogoutWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit LogoutWindow(QWidget *parent = nullptr);
    ~LogoutWindow();

private slots:
    void on_btnYa_clicked();
    void on_btnTidak_clicked();

private:
    Ui::LogoutWindow *ui;
};

#endif 
