#include "user.h"

using namespace std;

// Default constructor
User::User() {
    id_ = 0;
    name_ = "";
    year_ = 0;
    zip_ = 0;
}

// Primary constructor
User::User(int id, string name, int year, int zip, set<int> friends) {
    id_ = id;
    name_ = name;
    year_ = year;
    zip_ = zip;
    friends_ = friends;
}

// Accessor
int User::getId() {
    return id_;
}

string User::getName() {
    return name_;
}

int User::getYear() {
    return year_;
}

int User::getZip() {
    return zip_;
}

set<int>& User::getFriends() {
    return friends_;
}

void User::addFriend(int id) {
    friends_.insert(id);
}

void User::deleteFriend(int id) {
    friends_.erase(id);
}

void User::addPost(Post* post) {
    messages_.push_back(post);
}

vector<Post*> User::getPosts() {
    return messages_;
}

string User::getPostsString(int howMany, bool showOnlyPublic) {
    string result = "";
    int count = 0;

    for (int i = messages_.size() - 1; i >= 0 && count < howMany; i--) {
        Post* post = messages_[i];

        if (showOnlyPublic && !post->getIsPublic()) {
            continue;
        }

        if (count > 0) {
            result += "\n\n";
        }

        result += post->toString();
        count++;
    }

    return result;
}
