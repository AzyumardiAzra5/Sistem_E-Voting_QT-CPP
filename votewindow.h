#ifndef VOTEWINDOW_H
#define VOTEWINDOW_H

#include <QMainWindow>
#include <QButtonGroup>

namespace Ui {
class VoteWindow;
}

class VoteWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit VoteWindow(const QString &username, QWidget *parent = nullptr);
    ~VoteWindow();

private slots:
    void on_btnVote_clicked();
    void on_btnLogout_clicked();

private:
    Ui::VoteWindow *ui;
    QString m_username;
    QButtonGroup *groupKandidat;

    void loadKandidat();
    bool sudahVote();
    void centerWindow();   
};

#endif 
