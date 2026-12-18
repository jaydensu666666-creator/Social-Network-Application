#include "network.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <queue> // for bfs
#include <stack> // for dfs
#include <algorithm>
#include <cctype>

using namespace std;

// Default constructor
Network::Network() {}

void Network::addUser(User* user) {
    users_.push_back(user);
}

int Network::addConnection(string s1, string s2) {
    int id1 = getId(s1);
    int id2 = getId(s2);
    
    // if user is invalid
    if (id1 == -1 || id2 == -1) {
        return -1;
    }
    
    users_[id1]->addFriend(id2);
    users_[id2]->addFriend(id1);
    
    return 0;
}

int Network::deleteConnection(string s1, string s2) {
    int id1 = getId(s1);
    int id2 = getId(s2);
    
    // if user is invalid
    if (id1 == -1 || id2 == -1) {
        return -1;
    }
    
    users_[id1]->deleteFriend(id2);
    users_[id2]->deleteFriend(id1);
    
    return 0;
}

int Network::getId(string name) {
    for (size_t i = 0; i < users_.size(); i++) {
        // run through all the users and return correct index
        if (users_[i]->getName() == name) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

vector<int> Network::searchUsers(const string& query) {
    vector<int> matches;

    if (query.empty()) {
        return matches;
    }

    string lowercaseQuery = query;
    transform(lowercaseQuery.begin(), lowercaseQuery.end(), lowercaseQuery.begin(),
              [](unsigned char character) { return static_cast<char>(tolower(character)); });

    for (size_t i = 0; i < users_.size(); i++) {
        string lowercaseName = users_[i]->getName();
        transform(lowercaseName.begin(), lowercaseName.end(), lowercaseName.begin(),
                  [](unsigned char character) { return static_cast<char>(tolower(character)); });

        if (lowercaseName.find(lowercaseQuery) != string::npos) {
            matches.push_back(static_cast<int>(i));
        }
    }

    return matches;
}

int Network::readUsers(char *fname) {
    ifstream file(fname);
    if(!file.is_open()) {
        return -1;
    }
    
    // read total users
    int n;
    file >> n;
    file.ignore();
    
    // repeat every user
    for (int i = 0; i < n; i++) {
        int id, year, zip;
        string name, line;
        
        // read user id
        file >> id;
        file.ignore();
        
        // read user name
        getline(file, name);
        name.erase(0, name.find_first_not_of(" \t")); // removes leading spaces
        
        // read user birth year
        file >> year;
        file.ignore();
        
        // read user zip code
        file >> zip;
        file.ignore();
        
        // read friend line
        getline(file, line);
        
        // convert to numbers
        stringstream ss(line);
        set<int> friends;
        int f;
        while (ss >> f) {
            friends.insert(f);
        }
        
        // create and store user
        User* u = new User(id, name, year, zip, friends);
        users_.push_back(u);
    }
    return 0;
}

int Network::writeUsers(char *fname) {
    ofstream file(fname);
    if (!file.is_open()) {
        return -1;
    }
    
    // write total user
    file << users_.size() << endl;
    
    // repeat every user
    for (size_t i = 0; i < users_.size(); i++) {
        User* u = users_[i];
        
        // write user id, name, birth year, and zip code
        file << u->getId() << endl;
        file << u->getName() << endl;
        file << u->getYear() << endl;
        file << u->getZip() << endl;
        
        // write friend list
        for (int f : u->getFriends()) {
            file << f << " ";
        }
        file << endl;
    }
    return 0;
}

int Network::numUsers() {
    return users_.size();
}

User* Network::getUser(int id) {
    if (id < 0 || id >= static_cast<int>(users_.size())) {
        return nullptr;
    }
    return users_[id];
}

vector<int> Network::shortestPath(int from, int to) {
    vector<int> path;
    
    // path check
    if (from < 0 || from >= static_cast<int>(users_.size()) || to < 0 || to >= static_cast<int>(users_.size())) {
        return path;
    }
    
    queue<int> q;
    vector<bool> visited(users_.size(), false);
    vector<int> previous(users_.size(), -1);
    
    q.push(from);
    visited[from] = true;
    
    while (!q.empty()) {
        int current = q.front();
        q.pop();
        
        for (int neighbor : users_[current]->getFriends()) {
            if (!visited[neighbor]) {
                q.push(neighbor);
                visited[neighbor] = true;
                previous[neighbor] = current;
            }
        }
    }
    
    if (!visited[to]) {
        return path;
    }
    
    int current = to;
    while (current != -1) {
        path.push_back(current);
        current = previous[current];
    }
    
    reverse(path.begin(), path.end());
    return path;
}

vector<int> Network::distanceUser(int from, int& to, int distance) {
    vector<int> path;
    
    if (from < 0 || from >= static_cast<int>(users_.size())) {
        to = -1;
        return path;
    }
    
    queue<int> q;
    vector<bool> visited(users_.size(), false);
    vector<int> dist(users_.size(), -1);
    vector<int> previous(users_.size(), -1);
    
    q.push(from);
    visited[from] = true;
    dist[from] = 0;
    
    while (!q.empty()) {
        int current = q.front();
        q.pop();
        
        if (dist[current] == distance) {
            to = current;
            
            // build path
            int temp = current;
            while (temp != -1) {
                path.push_back(temp);
                temp = previous[temp];
            }
            
            reverse(path.begin(), path.end());
            return path;
        }
        
        for (int neighbor : users_[current]->getFriends()) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                q.push(neighbor);
                dist[neighbor] = dist[current] + 1;
                previous[neighbor] = current;
            }
        }
    }
    
    // if not found
    to = -1;
    return path;
}

vector<int> Network::suggestFriends(int who, int& score) {
    vector<int> suggestions;
    
    if (who < 0 || who >= static_cast<int>(users_.size())) {
        score = 0;
        return suggestions;
    }
    
    set<int> whoFriends = users_[who]->getFriends();
    vector<int> scores(users_.size(), 0);
    
    // record score for candidate
    for (int friendId : whoFriends) {
        for (int candidate : users_[friendId]->getFriends()) {
            if (candidate != who && whoFriends.find(candidate) == whoFriends.end()) {
                scores[candidate]++;
            }
        }
    }
    
    score = 0;
    
    for (size_t i = 0; i < scores.size(); i++) {
        if (scores[i] > score) {
            score = scores[i];
        }
    }
    
    if (score == 0) {
        return suggestions;
    }
    
    for (size_t i = 0; i < scores.size(); i++) {
        if (scores[i] == score) {
            suggestions.push_back(i);
        }
    }
    
    return suggestions;
}

vector<vector<int> > Network::groups() {
    vector<vector<int> > result;
    vector<bool> visited(users_.size(), false);
    
    for (size_t i = 0; i < users_.size(); i++) {
        if (!visited[i]) {
            vector<int> component;
            stack<int> stk;
            
            stk.push(static_cast<int>(i));
            
            while (!stk.empty()) {
                int current = stk.top();
                stk.pop();
                
                if (!visited[current]) {
                    visited[current] = true;
                    component.push_back(current);
                    
                    for (int neighbor : users_[current]->getFriends()) {
                        if (!visited[neighbor]) {
                            stk.push(static_cast<int>(neighbor));
                        }
                    }
                }
            }
            
            result.push_back(component);
        }
    }
    
    return result;
}

void Network::addPost(int ownerId, string message, int likes, bool isIncoming, string authorName, bool isPublic) {
    int messageId = 0;

    for (size_t i = 0; i < users_.size(); i++) {
        messageId += users_[i]->getPosts().size();
    }

    Post* p;

    if (isIncoming) {
        p = new IncomingPost(messageId, ownerId, message, likes, isPublic, authorName);
    } else {
        p = new Post(messageId, ownerId, message, likes);
    }

    users_[ownerId]->addPost(p);
}

string Network::getPostsString(int ownerId, int howMany, bool showOnlyPublic) {
    return users_[ownerId]->getPostsString(howMany, showOnlyPublic);
}

int Network::readPosts(char* fname) {
    ifstream file(fname);

    if (!file.is_open()) {
        return -1;
    }

    int numPosts;
    file >> numPosts;
    file.ignore();

    for (int i = 0; i < numPosts; i++) {
        int messageId;
        string message;
        int ownerId;
        int likes;

        file >> messageId;
        file.ignore();

        getline(file, message);
        message.erase(0, message.find_first_not_of(" \t"));

        file >> ownerId;
        file >> likes;
        file.ignore();

        string nextLine;
        getline(file, nextLine);

        if (nextLine == "") {
            Post* p = new Post(messageId, ownerId, message, likes);
            users_[ownerId]->addPost(p);
        } else {
            nextLine.erase(0, nextLine.find_first_not_of(" \t"));

            bool isPublic = (nextLine == "public");

            string author;
            getline(file, author);
            author.erase(0, author.find_first_not_of(" \t"));

            Post* p = new IncomingPost(messageId, ownerId, message, likes,
                                       isPublic, author);
            users_[ownerId]->addPost(p);
        }
    }

    return 0;
}

// helper for write post
bool comparePosts(Post* a, Post* b) {
    return a->getMessageId() < b->getMessageId();
}


int Network::writePosts(char* fname) {
    ofstream file(fname);

    if (!file.is_open()) {
        return -1;
    }

    vector<Post*> allPosts;

    for (size_t i = 0; i < users_.size(); i++) {
        vector<Post*> posts = users_[i]->getPosts();

        for (size_t j = 0; j < posts.size(); j++) {
            allPosts.push_back(posts[j]);
        }
    }

    sort(allPosts.begin(), allPosts.end(),
             [](Post* a, Post* b) {
                 return a->getMessageId() < b->getMessageId();
             });

    file << allPosts.size() << endl;

    for (size_t i = 0; i < allPosts.size(); i++) {
        Post* p = allPosts[i];

        file << p->getMessageId() << endl;
        file << "\t" << p->getMessage() << endl;
        file << "\t" << p->getOwnerId() << endl;
        file << "\t" << p->getLikes() << endl;

        if (p->getAuthor() != "") {
            if (p->getIsPublic()) {
                file << "\tpublic" << endl;
            } else {
                file << "\tprivate" << endl;
            }

            file << "\t" << p->getAuthor() << endl;
        }
        file << endl;
    }
    return 0;
}
