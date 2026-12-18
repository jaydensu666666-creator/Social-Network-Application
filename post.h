#ifndef POST_H
#define POST_H

#include <string>

class Post {
private:
    int messageId_;
    int ownerId_;
    std::string message_;
    int likes_;

public:
    // PRE: none
    // POST: initializes all fields to default values
    Post();

    // PRE: messageId >= 0, ownerId >= 0, likes >= 0
    // POST: initializes fields with given values
    Post(int messageId, int ownerId, std::string message, int likes);

    // PRE: none
    // POST: returns string
    std::string toString();

    // PRE: none
    // POST: returns messageId_
    int getMessageId();

    // PRE: none
    // POST: returns ownerId_
    int getOwnerId();

    // PRE: none
    // POST: returns message_
    std::string getMessage();

    // PRE: none
    // POST: returns likes_
    int getLikes();

    // PRE: none
    // POST: returns ""
    virtual std::string getAuthor();

    // PRE: none
    // POST: returns true
    virtual bool getIsPublic();
};


class IncomingPost : public Post {
private:
    std::string author_;
    bool isPublic_;

public:
    // PRE: none
    // POST: initializes all fields to default values
    IncomingPost();

    // PRE: messageId >= 0, ownerId >= 0, likes >= 0
    // POST: initializes all fields
    IncomingPost(int messageId, int ownerId, std::string message, int likes, bool isPublic, std::string author);

    // PRE: none
    // POST: returns author_
    std::string getAuthor();

    // PRE: none
    // POST: returns isPublic_
    bool getIsPublic();

    // PRE: none
    // POST: returns formatted string with author and privacy
    std::string toString();
};

#endif
