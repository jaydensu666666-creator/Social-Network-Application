#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "network.h"

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

    void loginButtonClicked();
    void showProfilePage(int userId);
    void friendClicked(int row, int column);
    void backToMyProfileClicked();
    void addFriendButtonClicked();
    void deleteFriendButtonClicked();
    void addPostButtonClicked();
    void suggestionClicked(int row, int column);
    void searchButtonClicked();
    void createAccountButtonClicked();

private:
    Ui::MainWindow *ui;
    Network network_;
    int currentUserId_;
    int displayedUserId_;
};
#endif // MAINWINDOW_H
