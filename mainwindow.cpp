#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QColor>
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QPalette>
#include <QStandardPaths>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QStringList>
#include <QTextEdit>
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

std::string demoDataFilePath(const char* fileName) {
    QString base = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(base);
    return QDir(base).filePath(fileName).toStdString();
}

bool resetDemoFiles() {
    QString base = QString::fromStdString(demoDataFilePath(""));
    QDir().mkpath(base);

    for (const char* fileName : {"users.txt", "posts.txt"}) {
        QString source = QString::fromStdString(dataFilePath(fileName));
        QString destination = QString::fromStdString(demoDataFilePath(fileName));
        if (!QFile::exists(source)) {
            return false;
        }
        QFile::remove(destination);
        if (!QFile::copy(source, destination)) {
            return false;
        }
    }
    return true;
}

void configureTextEdit(QTextEdit* textEdit) {
    textEdit->setAutoFillBackground(true);
    QPalette palette = textEdit->palette();
    palette.setColor(QPalette::Base, QColor("#ffffff"));
    palette.setColor(QPalette::Text, QColor("#202124"));
    palette.setColor(QPalette::PlaceholderText, QColor("#70757a"));
    palette.setColor(QPalette::Highlight, QColor("#1976d2"));
    palette.setColor(QPalette::HighlightedText, QColor("#ffffff"));
    textEdit->setPalette(palette);
}

void configureTable(QTableWidget* table) {
    table->setAutoFillBackground(true);
    QPalette palette = table->palette();
    palette.setColor(QPalette::Base, QColor("#ffffff"));
    palette.setColor(QPalette::AlternateBase, QColor("#f8fafc"));
    palette.setColor(QPalette::Text, QColor("#202124"));
    palette.setColor(QPalette::Highlight, QColor("#1976d2"));
    palette.setColor(QPalette::HighlightedText, QColor("#ffffff"));
    table->setPalette(palette);
}
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , currentUserId_(-1)
    , displayedUserId_(-1)
    , demoMode_(false)
{
    ui->setupUi(this);
    setWindowTitle("Social Network");

    ui->nameTextEdit->setPlaceholderText("Example: Aled Montes");
    ui->searchTextEdit->setPlaceholderText("Try 'Aled' or 'Gray'");
    ui->newNameTextEdit->setPlaceholderText("Full name");
    ui->yearTextEdit->setPlaceholderText("Birth year");
    ui->zipTextEdit->setPlaceholderText("ZIP code");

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
    ui->logoutButton->hide();
    ui->searchResultsTable->hide();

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

    connect(ui->demoLoginButton, &QPushButton::clicked,
            this, &MainWindow::demoLoginButtonClicked);

    connect(ui->logoutButton, &QPushButton::clicked,
            this, &MainWindow::logoutButtonClicked);

    connect(ui->searchResultsTable, &QTableWidget::cellClicked,
            this, &MainWindow::searchResultClicked);

    setStyleSheet(
        "QMainWindow { background: #f4f6f8; }"
        "QLabel { color: #263238; background: transparent; }"
        "QPushButton { background: #1976d2; color: #ffffff; border-radius: 4px; padding: 6px; }"
        "QPushButton:hover { background: #1565c0; }"
        "QPushButton:pressed { background: #0d47a1; }"
        "QTextEdit { background: #ffffff; color: #202124; border: 1px solid #b0bec5; border-radius: 3px; selection-background-color: #1976d2; selection-color: #ffffff; }"
        "QTableWidget { background: #ffffff; color: #202124; alternate-background-color: #f8fafc; border: 1px solid #cfd8dc; selection-background-color: #1976d2; selection-color: #ffffff; }"
        "QTableWidget::item { color: #202124; }"
        "QTableWidget::item:selected { background: #1976d2; color: #ffffff; }"
        "QHeaderView::section { background: #e8eef3; color: #263238; }"
        "QMenuBar, QStatusBar { background: #ffffff; color: #263238; }");

    configureTextEdit(ui->nameTextEdit);
    configureTextEdit(ui->searchTextEdit);
    configureTextEdit(ui->newNameTextEdit);
    configureTextEdit(ui->yearTextEdit);
    configureTextEdit(ui->zipTextEdit);
    configureTextEdit(ui->postTextEdit);

    configureTable(ui->friendsTable);
    configureTable(ui->suggestionsTable);
    configureTable(ui->searchResultsTable);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::loginButtonClicked() {
    QString qname = ui->nameTextEdit->toPlainText().trimmed();
    string name = qname.toStdString();

    int userId = network_.getId(name);

    if (qname.isEmpty()) {
        ui->nameLabel->setText("Enter an existing name, for example 'Aled Montes'.");
        return;
    }

    if(userId == -1) {
        ui->nameLabel->setText("Account not found. Check spelling or use Login as Demo User.");
        ui->nameTextEdit->clear();
    } else {
        currentUserId_ = userId;

        ui->nameLabel->hide();
        ui->nameTextEdit->hide();
        ui->loginButton->hide();
        ui->demoLoginButton->hide();
        ui->createAccountLabel->hide();
        ui->newNameTextEdit->hide();
        ui->yearTextEdit->hide();
        ui->zipTextEdit->hide();
        ui->createAccountButton->hide();
        ui->createStatusLabel->hide();
        ui->searchLabel->show();
        ui->searchTextEdit->show();
        ui->searchButton->show();
        ui->logoutButton->show();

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
        ui->searchResultsTable->hide();
        ui->relationshipLabel->hide();
        ui->searchTextEdit->clear();
        showProfilePage(friendId);
    }
}

void MainWindow::addFriendButtonClicked() {
    User* displayedUser = network_.getUser(displayedUserId_);

    if (displayedUser != nullptr && displayedUserId_ != currentUserId_) {
        network_.addConnection(network_.getUser(currentUserId_)->getName(),
                               displayedUser->getName());

        std::string usersFile = demoMode_ ? demoDataFilePath("users.txt") : dataFilePath("users.txt");
        network_.writeUsers(usersFile.data());

        showProfilePage(displayedUserId_);
    }
}

void MainWindow::deleteFriendButtonClicked() {
    User* displayedUser = network_.getUser(displayedUserId_);

    if (displayedUser != nullptr && displayedUserId_ != currentUserId_) {
        network_.deleteConnection(network_.getUser(currentUserId_)->getName(),
                                  displayedUser->getName());

        std::string usersFile = demoMode_ ? demoDataFilePath("users.txt") : dataFilePath("users.txt");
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

    std::string usersFile = demoMode_ ? demoDataFilePath("users.txt") : dataFilePath("users.txt");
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

    std::string postsFile = demoMode_ ? demoDataFilePath("posts.txt") : dataFilePath("posts.txt");
    network_.writePosts(postsFile.data());

    ui->postTextEdit->clear();

    showProfilePage(displayedUserId_);
}

void MainWindow::backToMyProfileClicked()
{
    showProfilePage(currentUserId_);
}

void MainWindow::searchButtonClicked() {
    QString queryText = ui->searchTextEdit->toPlainText().trimmed();

    if (queryText.isEmpty()) {
        ui->relationshipLabel->show();
        ui->relationshipLabel->setText("Enter part of a name, such as 'Aled' or 'Gray'.");
        ui->searchResultsTable->hide();
        return;
    }

    std::vector<int> matches = network_.searchUsers(queryText.toStdString());

    if (matches.empty()) {
        ui->relationshipLabel->show();
        ui->relationshipLabel->setText(QString("No users found for \"%1\".").arg(queryText));
        ui->searchResultsTable->hide();
        ui->searchTextEdit->clear();
        return;
    }

    if (matches.size() == 1) {
        ui->searchResultsTable->hide();
        ui->searchTextEdit->clear();
        ui->relationshipLabel->hide();
        showProfilePage(matches.front());
        return;
    }

    ui->relationshipLabel->show();
    ui->relationshipLabel->setText(QString::number(matches.size()) + " matches. Select a name below.");
    ui->searchResultsTable->show();
    ui->searchResultsTable->setRowCount(static_cast<int>(matches.size()));
    ui->searchResultsTable->setColumnCount(1);
    ui->searchResultsTable->setHorizontalHeaderLabels(QStringList() << "Search Results");

    for (int row = 0; row < static_cast<int>(matches.size()); row++) {
        User* match = network_.getUser(matches[row]);
        ui->searchResultsTable->setItem(row, 0,
            new QTableWidgetItem(QString::fromStdString(match->getName())));
    }
}

void MainWindow::searchResultClicked(int row, int column) {
    (void)column;
    QTableWidgetItem* item = ui->searchResultsTable->item(row, 0);
    if (item == nullptr) {
        return;
    }

    int userId = network_.getId(item->text().toStdString());
    if (userId != -1) {
        ui->searchResultsTable->hide();
        ui->relationshipLabel->hide();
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
        ui->createStatusLabel->setText("Enter a numeric birth year and ZIP code.");
        return;
    }

    if (year < 1900 || year > 2100) {
        ui->createStatusLabel->setText("Enter a birth year between 1900 and 2100.");
        return;
    }

    if (zip < 0 || zip > 99999) {
        ui->createStatusLabel->setText("Enter a valid 5-digit ZIP code.");
        return;
    }

    set<int> friends;
    int id = network_.numUsers();
    User* newUser = new User(id, name, year, zip, friends);
    network_.addUser(newUser);

    std::string usersFile = demoMode_ ? demoDataFilePath("users.txt") : dataFilePath("users.txt");
    network_.writeUsers(usersFile.data());

    currentUserId_ = id;

    ui->nameLabel->hide();
    ui->nameTextEdit->hide();
    ui->loginButton->hide();
    ui->demoLoginButton->hide();
    ui->createAccountLabel->hide();
    ui->newNameTextEdit->hide();
    ui->yearTextEdit->hide();
    ui->zipTextEdit->hide();
    ui->createAccountButton->hide();
    ui->createStatusLabel->hide();
    ui->searchLabel->show();
    ui->searchTextEdit->show();
    ui->searchButton->show();
    ui->logoutButton->show();

    showProfilePage(currentUserId_);
}

void MainWindow::demoLoginButtonClicked() {
    if (!resetDemoFiles()) {
        ui->nameLabel->setText("Demo data could not be prepared. Use an existing account instead.");
        return;
    }

    demoMode_ = true;
    network_ = Network();

    std::string usersFile = demoDataFilePath("users.txt");
    std::string postsFile = demoDataFilePath("posts.txt");

    if (network_.readUsers(usersFile.data()) != 0 || network_.readPosts(postsFile.data()) != 0) {
        ui->nameLabel->setText("Demo data could not be loaded. Try again or use normal login.");
        demoMode_ = false;
        return;
    }

    ui->nameTextEdit->setPlainText("Aled Montes");
    loginButtonClicked();
}

void MainWindow::logoutButtonClicked() {
    demoMode_ = false;
    network_ = Network();

    std::string usersFile = dataFilePath("users.txt");
    std::string postsFile = dataFilePath("posts.txt");
    network_.readUsers(usersFile.data());
    network_.readPosts(postsFile.data());

    currentUserId_ = -1;
    displayedUserId_ = -1;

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
    ui->searchResultsTable->hide();
    ui->relationshipLabel->hide();
    ui->postTextEdit->hide();
    ui->addPostButton->hide();
    ui->logoutButton->hide();

    ui->nameLabel->show();
    ui->nameTextEdit->show();
    ui->loginButton->show();
    ui->demoLoginButton->show();
    ui->createAccountLabel->show();
    ui->newNameTextEdit->show();
    ui->yearTextEdit->show();
    ui->zipTextEdit->show();
    ui->createAccountButton->show();
    ui->createStatusLabel->show();

    ui->nameLabel->setText("Login to an existing account");
    ui->nameTextEdit->clear();
    ui->createStatusLabel->clear();
}
