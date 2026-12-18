#ifndef NETWORK_H
#define NETWORK_H

#include <string>
#include <vector>
#include "user.h"
#include "post.h"

class Network {
public:
    // Pre: none
    // Post: creates an empty network
    Network();
    
    // Pre: user is a valid User pointer
    // Post: adds user to the network
    void addUser(User* user);
    
    // Pre: s1 and s2 are user names
    // Post: adds friendship is both users exist
    int addConnection(std::string s1, std::string s2);
    
    // Pre: s1 and s2 are user names
    // Post: delete friendship if both users exist
    int deleteConnection(std::string s1, std::string s2);
    
    // Pre: name is a user name
    // Post: returns user ID if found
    int getId(std::string name);
    
    // Pre: fname is a vaild file name
    // Post: reads users from file into network
    int readUsers(char *fname);
    
    // Pre: fname is a vaild file name
    // Post: writes all users to file
    int writeUsers(char *fname);
    
    // Pre: none
    // Post: returns number of users in the network
    int numUsers();
    
    // Pre: id is an integer
    // Post: returns pointer to user if vaild
    User* getUser(int id);
    
    // Pre: from and to are valid user IDs
    // Post: returns a shortest path from user from to user to
    std::vector<int> shortestPath(int from, int to);
    
    // Pre: from is a valid user ID, distance >= 0
    // Post: finds distance between two users
    std::vector<int> distanceUser(int from, int& to, int distance);
    
    // Pre: who is a valid user ID
    // Post: returns IDs of suggested friends with the highest score
    std::vector<int> suggestFriends(int who, int& score);
    
    // Pre: none
    // Post: returns a list of connected components in the network;
    std::vector<std::vector<int> > groups();
    
    // Pre: ownerId is a valid user ID
    // Post: adds a post to the owner user's messages_
    void addPost(int ownerId, std::string message, int likes,
                 bool isIncoming, std::string authorName, bool isPublic);

    // Pre: ownerId is a valid user ID
    // Post: returns owner's posts string
    std::string getPostsString(int ownerId, int howMany, bool showOnlyPublic);

    // Pre: fname is a valid file name
    // Post: reads posts from file
    int readPosts(char* fname);

    // Pre: fname is a valid file name
    // Post: writes posts to file
    int writePosts(char* fname);

    // Pre: query is a user-name search string
    // Post: returns IDs whose names contain query, ignoring case
    std::vector<int> searchUsers(const std::string& query);
private:
    std::vector<User*> users_;
    
};

#endif
