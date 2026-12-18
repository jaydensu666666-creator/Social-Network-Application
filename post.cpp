#include "post.h"
using namespace std;

// Post Class

// default constructor
Post::Post() {
    messageId_ = 0;
    ownerId_ = 0;
    message_ = "";
    likes_ = 0;
}

// parameterized constructor
Post::Post(int messageId, int ownerId, string message, int likes) {
    messageId_ = messageId;
    ownerId_ = ownerId;
    message_ = message;
    likes_ = likes;
}

// toString
string Post::toString() {
    return message_ + " Liked by " + to_string(likes_) + " people";
}

// getters
int Post::getMessageId() {
    return messageId_;
}

int Post::getOwnerId() {
    return ownerId_;
}

string Post::getMessage() {
    return message_;
}

int Post::getLikes() {
    return likes_;
}

// virtual functions
string Post::getAuthor() {
    return "";
}

bool Post::getIsPublic() {
    return true;
}


// IncomingPost Class

// default constructor
IncomingPost::IncomingPost() : Post() {
    author_ = "";
    isPublic_ = true;
}

// parameterized constructor
IncomingPost::IncomingPost(int messageId, int ownerId, string message,
                           int likes, bool isPublic, string author)
    : Post(messageId, ownerId, message, likes) {
    author_ = author;
    isPublic_ = isPublic;
}

// getters
string IncomingPost::getAuthor() {
    return author_;
}

bool IncomingPost::getIsPublic() {
    return isPublic_;
}

// toString
string IncomingPost::toString() {
    string result = author_ + " wrote";

    if (!isPublic_) {
        result += " (private)";
    }

    result += ": " + Post::toString();
    return result;
}
