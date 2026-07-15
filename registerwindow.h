#ifndef REGISTERWINDOW_H
#define REGISTERWINDOW_H

#include <QMainWindow>

namespace Ui {
class RegisterWindow;
}

class RegisterWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit RegisterWindow(QWidget *parent = nullptr);
    ~RegisterWindow();

private slots:
    void on_btnRegister_clicked();

private:
    Ui::RegisterWindow *ui;

    // role otomatis pemilih
    bool simpanUser(const QString &username,
                    const QString &password);
};

#endif
