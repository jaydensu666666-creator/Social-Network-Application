#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QStringList>
#include <vector>
#include <set>
#include <string>

using namespace std;

namespace {
std::string dataFilePath(const char* fileName) {
    QString workingDirectoryFile = QDir::current().filePath(fileName);
    if (QFile::exists(workingDirectoryFile)) {
        return workingDirectoryFile.toStdString();
    }

    QDir applicationDirectory(QCoreApplication::applicationDirPath());
    QString applicationFile = applicationDirectory.filePath(fileName);
    if (QFile::exists(applicationFile)) {
        return applicationFile.toStdString();
    }

    QString resourceFile = applicationDirectory.filePath("../Resources/" + QString::fromLatin1(fileName));
    if (QFile::exists(resourceFile)) {
        return resourceFile.toStdString();
    }

    return workingDirectoryFile.toStdString();
}
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , currentUserId_(-1)
    , displayedUserId_(-1)
{
    ui->setupUi(this);

    std::string usersFile = dataFilePath("users.txt");
    network_.readUsers(usersFile.data());

    std::string postsFile = dataFilePath("posts.txt");
    network_.readPosts(postsFile.data());

    //hide text and buttons
    ui->profileLabel->hide();
    ui->friendsTable->hide();
    ui->postsLabel->hide();
    ui->backButton->hide();
    ui->suggestionsTable->hide();
    ui->addFriendButton->hide();
    ui->deleteFriendButton->hide();
    ui->searchLabel->hide();
    ui->searchTextEdit->hide();
    ui->searchButton->hide();
    ui->relationshipLabel->hide();
    ui->postTextEdit->hide();
    ui->addPostButton->hide();

    connect(ui->loginButton, &QPushButton::clicked,
            this, &MainWindow::loginButtonClicked);

    connect(ui->friendsTable, &QTableWidget::cellClicked,
            this, &MainWindow::friendClicked);

    connect(ui->backButton, &QPushButton::clicked,
            this, &MainWindow::backToMyProfileClicked);

    connect(ui->addFriendButton, &QPushButton::clicked,
            this, &MainWindow::addFriendButtonClicked);

    connect(ui->deleteFriendButton, &QPushButton::clicked,
            this, &MainWindow::deleteFriendButtonClicked);

    connect(ui->addPostButton, &QPushButton::clicked,
            this, &MainWindow::addPostButtonClicked);

    connect(ui->suggestionsTable, &QTableWidget::cellClicked,
            this, &MainWindow::suggestionClicked);

    connect(ui->searchButton, &QPushButton::clicked,
            this, &MainWindow::searchButtonClicked);

    connect(ui->createAccountButton, &QPushButton::clicked,
            this, &MainWindow::createAccountButtonClicked);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::loginButtonClicked() {
    QString qname = ui->nameTextEdit->toPlainText().trimmed();
    string name = qname.toStdString();

    int userId = network_.getId(name);

    if(userId == -1) {
        ui->nameLabel->setText("Invalid name.");
        ui->nameTextEdit->clear();
    } else {
        currentUserId_ = userId;

        ui->nameLabel->hide();
        ui->nameTextEdit->hide();
        ui->loginButton->hide();
        ui->createAccountLabel->hide();
        ui->newNameTextEdit->hide();
        ui->yearTextEdit->hide();
        ui->zipTextEdit->hide();
        ui->createAccountButton->hide();
        ui->createStatusLabel->hide();
        ui->searchLabel->show();
        ui->searchTextEdit->show();
        ui->searchButton->show();

        showProfilePage(currentUserId_);
    }
}

void MainWindow::showProfilePage(int userId) {
    displayedUserId_ = userId;

    ui->profileLabel->show();
    ui->friendsTable->show();
    ui->postsLabel->show();
    ui->relationshipLabel->show();

    ui->postTextEdit->show();
    ui->addPostButton->show();

    User* user = network_.getUser(userId);
    set<int> myFriends = network_.getUser(currentUserId_)->getFriends();
    bool alreadyFriends = (myFriends.find(userId) != myFriends.end());

    if (userId == currentUserId_) {
        ui->profileLabel->setText("My Profile");
        ui->relationshipLabel->hide();
        ui->backButton->hide();
        ui->addFriendButton->hide();
        ui->deleteFriendButton->hide();
        ui->suggestionsTable->show();
    }
    else if (alreadyFriends) {
        ui->profileLabel->setText(QString::fromStdString(user->getName() + "'s Profile"));
        ui->relationshipLabel->setText("You are already friends.");
        ui->backButton->show();
        ui->addFriendButton->hide();
        ui->deleteFriendButton->show();
        ui->suggestionsTable->hide();
    }
    else {
        ui->profileLabel->setText(QString::fromStdString(user->getName() + "'s Profile"));
        ui->relationshipLabel->setText("You are not friends.");
        ui->backButton->show();
        ui->addFriendButton->show();
        ui->deleteFriendButton->hide();
        ui->suggestionsTable->hide();
    }

    // show posts
    bool showOnlyPublic = (userId != currentUserId_);
    std::string posts = network_.getPostsString(userId, 5, showOnlyPublic);
    ui->postsLabel->setText(QString::fromStdString(posts));

    // show friends
    std::set<int> friends = user->getFriends();

    ui->friendsTable->setRowCount(friends.size());
    ui->friendsTable->setColumnCount(1);
    ui->friendsTable->setHorizontalHeaderLabels(QStringList() << "Friends");

    int row = 0;
    for (int friendId : friends) {
        User* friendUser = network_.getUser(friendId);
        QString friendName = QString::fromStdString(friendUser->getName());

        ui->friendsTable->setItem(row, 0, new QTableWidgetItem(friendName));
        row++;
    }

    // friend suggestion
    int score;
    vector<int> suggestions = network_.suggestFriends(currentUserId_, score);

    ui->suggestionsTable->setRowCount(suggestions.size());
    ui->suggestionsTable->setColumnCount(2);
    ui->suggestionsTable->setHorizontalHeaderLabels(QStringList() << "Suggestions" << "Action");

    int row1 = 0;
    for (int suggestedId : suggestions) {
        User* suggestedUser = network_.getUser(suggestedId);
        QString name = QString::fromStdString(suggestedUser->getName());

        ui->suggestionsTable->setItem(row1, 0, new QTableWidgetItem(name));
        ui->suggestionsTable->setItem(row1, 1, new QTableWidgetItem("Add"));

        row1++;
    }
    // add or delete friend
    if (userId == currentUserId_) {
        ui->profileLabel->setText("My Profile");
        ui->relationshipLabel->hide();
        ui->backButton->hide();
        ui->addFriendButton->hide();
        ui->deleteFriendButton->hide();

        ui->suggestionsTable->show();
    }
    else if (alreadyFriends) {
        ui->profileLabel->setText(QString::fromStdString(user->getName() + "'s Profile"));
        ui->relationshipLabel->setText("You are already friends.");
        ui->backButton->show();
        ui->addFriendButton->hide();
        ui->deleteFriendButton->show();

        ui->suggestionsTable->hide();
    }
    else {
        ui->profileLabel->setText(QString::fromStdString(user->getName() + "'s Profile"));
        ui->relationshipLabel->setText("You are not friends.");
        ui->backButton->show();
        ui->addFriendButton->show();
        ui->deleteFriendButton->hide();

        ui->suggestionsTable->hide();
    }
}

void MainWindow::friendClicked(int row, int column) {
    (void)column;

    QTableWidgetItem* item = ui->friendsTable->item(row, 0);

    if (item == nullptr) {
        return;
    }

    string friendName = item->text().toStdString();
    int friendId = network_.getId(friendName);

    if (friendId != -1) {
        showProfilePage(friendId);
    }
}

void MainWindow::addFriendButtonClicked() {
    User* displayedUser = network_.getUser(displayedUserId_);

    if (displayedUser != nullptr && displayedUserId_ != currentUserId_) {
        network_.addConnection(network_.getUser(currentUserId_)->getName(),
                               displayedUser->getName());

        std::string usersFile = dataFilePath("users.txt");
        network_.writeUsers(usersFile.data());

        showProfilePage(displayedUserId_);
    }
}

void MainWindow::deleteFriendButtonClicked() {
    User* displayedUser = network_.getUser(displayedUserId_);

    if (displayedUser != nullptr && displayedUserId_ != currentUserId_) {
        network_.deleteConnection(network_.getUser(currentUserId_)->getName(),
                                  displayedUser->getName());

        std::string usersFile = dataFilePath("users.txt");
        network_.writeUsers(usersFile.data());

        showProfilePage(displayedUserId_);
    }
}

void MainWindow::suggestionClicked(int row, int column) {
    // Only add friend if user clicks the "Add" column
    if (column != 1) {
        return;
    }

    QTableWidgetItem* nameItem = ui->suggestionsTable->item(row, 0);

    if (nameItem == nullptr) {
        return;
    }

    string suggestedName = nameItem->text().toStdString();
    string myName = network_.getUser(currentUserId_)->getName();

    network_.addConnection(myName, suggestedName);

    std::string usersFile = dataFilePath("users.txt");
    network_.writeUsers(usersFile.data());

    showProfilePage(currentUserId_);
}

void MainWindow::addPostButtonClicked() {
    QString qpost = ui->postTextEdit->toPlainText().trimmed();

    if (qpost.isEmpty()) {
        return;
    }

    string message = qpost.toStdString();

    if (displayedUserId_ == currentUserId_) {
        network_.addPost(currentUserId_, message, 0, false, "", true);
    }
    else {
        string authorName = network_.getUser(currentUserId_)->getName();
        network_.addPost(displayedUserId_, message, 0, true, authorName, true);
    }

    std::string postsFile = dataFilePath("posts.txt");
    network_.writePosts(postsFile.data());

    ui->postTextEdit->clear();

    showProfilePage(displayedUserId_);
}

void MainWindow::backToMyProfileClicked()
{
    showProfilePage(currentUserId_);
}

void MainWindow::searchButtonClicked() {
    QString qname = ui->searchTextEdit->toPlainText().trimmed();
    string name = qname.toStdString();

    int userId = network_.getId(name);

    if (userId == -1) {
        ui->relationshipLabel->show();
        ui->relationshipLabel->setText("User not found.");
        ui->searchTextEdit->clear();
    }
    else {
        ui->searchTextEdit->clear();
        showProfilePage(userId);
    }
}

void MainWindow::createAccountButtonClicked() {
    QString qname = ui->newNameTextEdit->toPlainText().trimmed();
    QString qyear = ui->yearTextEdit->toPlainText().trimmed();
    QString qzip = ui->zipTextEdit->toPlainText().trimmed();

    if (qname.isEmpty() || qyear.isEmpty() || qzip.isEmpty()) {
        ui->createStatusLabel->setText("Please fill out all fields.");
        return;
    }

    string name = qname.toStdString();

    if (network_.getId(name) != -1) {
        ui->createStatusLabel->setText("That user already exists.");
        ui->newNameTextEdit->clear();
        return;
    }

    bool validYear;
    bool validZip;
    int year = qyear.toInt(&validYear);
    int zip = qzip.toInt(&validZip);

    if (!validYear || !validZip) {
        ui->createStatusLabel->setText("Year and zip must be numbers.");
        return;
    }

    set<int> friends;
    int id = network_.numUsers();
    User* newUser = new User(id, name, year, zip, friends);

    network_.addUser(newUser);

    std::string usersFile = dataFilePath("users.txt");
    network_.writeUsers(usersFile.data());

    currentUserId_ = id;

    ui->nameLabel->hide();
    ui->nameTextEdit->hide();
    ui->loginButton->hide();
    ui->createAccountLabel->hide();
    ui->newNameTextEdit->hide();
    ui->yearTextEdit->hide();
    ui->zipTextEdit->hide();
    ui->createAccountButton->hide();
    ui->createStatusLabel->hide();
    ui->searchLabel->show();
    ui->searchTextEdit->show();
    ui->searchButton->show();

    showProfilePage(currentUserId_);
}
