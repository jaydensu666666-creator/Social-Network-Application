#ifndef USER_H
#define USER_H

#include <string>
#include <set>
#include <vector>
#include "post.h"

class User {
public:
    // Pre: none
    // Post: creates a user with default values
    User();
    
    // Pre: id, name, year, zip, friends are given
    // Post: creates a user with the given field values
    User(int id, std::string name, int year, int zip, std::set<int> friends);
    
    // Pre: none
    // Post: return User ID
    int getId();
    
    // Pre: none
    // Post: return user name
    std::string getName();
    
    // Pre: none
    // Post: returns user birth year
    int getYear();
    
    // Pre: none
    // Post: return user zip code
    int getZip();
    
    // Pre: none
    // Post: return reference to set of friend IDs
    std::set<int>& getFriends();
    
    // Pre: id is a valid user ID
    // Post: adds id to friends if not present
    void addFriend(int id);
    
    // Pre: id is a valid user ID
    // Post: delete id from friends if present
    void deleteFriend(int id);
    
    // Pre: post is a valid Post pointer
    // Post: adds post to messages_
    void addPost(Post* post);

    // Pre: none
    // Post: returns messages_
    std::vector<Post*> getPosts();

    // Pre: howMany >= 0
    // Post: returns most recent posts as a string
    std::string getPostsString(int howMany, bool showOnlyPublic);
private:
    int id_;
    std::string name_;
    int year_;
    int zip_;
    std::set<int> friends_;
    std::vector<Post*> messages_;
};

#endif
