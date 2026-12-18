# Social Network Application

A desktop social networking application built with C++ and Qt. It provides a small sample network with account creation, login, profiles, friendships, friend suggestions, and posts.

## Features

- Log in to an existing sample user or create a new account
- View a user's friends and recent posts
- Add or delete friendships
- Search for users
- View suggested friends based on shared connections
- Create public posts or incoming posts when posting on another user's profile
- Hide private incoming posts from users viewing someone else's profile
- Persist users, friendships, and posts to text files

## Technologies

- C++17
- Qt 6 Widgets
- qmake
- macOS (primary tested platform)

## Project Structure

```text
main.cpp             Application entry point
mainwindow.*         Qt UI controller and account/profile interactions
mainwindow.ui        Qt Designer interface definition
network.*            Network operations and graph algorithms
user.*               User data and post storage
post.*               Base and incoming post types
users.txt            Initial users and friendship data
posts.txt            Initial post data
SocialNetwork.pro    qmake project configuration
```

## Data Structures and Algorithms

- **User graph:** users are stored in a `vector<User*>`; each `User` stores friend IDs in a `set<int>`.
- **Posts:** each `User` stores a `vector<Post*>`, with incoming posts represented by the `IncomingPost` subclass.
- **Breadth-first search:** finds a shortest friendship path and users at a given distance.
- **Friend suggestions:** scores candidates by counting mutual friends through their first-degree friendship connections and selects the highest-scoring candidates.
- **Connected components:** uses depth-first traversal with an explicit stack to identify network groups.

## Build and Run on macOS

Requirements:

- Qt 6.12.0 or a compatible Qt 6 installation with Qt Widgets
- Xcode 26.2 and its macOS 26.2 SDK, or a compatible Xcode/SDK pair
- qmake6
- macOS on Apple silicon (the tested configuration)

The clean build was verified with Qt 6.12.0, Xcode 26.2 (Clang 17), and the macOS 26.2 SDK.

```sh
cd /path/to/Social-Network-Application
mkdir -p build
cd build
export DEVELOPER_DIR=/Applications/Xcode.app/Contents/Developer
qmake6 ../SocialNetwork.pro
make -j4
cd ..
./build/SocialNetwork.app/Contents/MacOS/SocialNetwork
```

Running the executable from the project directory keeps `users.txt` and `posts.txt` available for startup and persistence. To launch through Finder, open `build/SocialNetwork.app`; the app must be able to locate the data files in the working directory or app bundle resources.

Using Qt Creator, open `SocialNetwork.pro`, configure a Qt 6 kit, and run the project. If Qt Creator uses Command Line Tools instead of the Xcode SDK, set the project kit to use the Xcode toolchain.

## File-Based Persistence

The application reads `users.txt` and `posts.txt` at startup and rewrites them after account creation, friendship changes, or post creation.

- `users.txt` stores the user count, IDs, names, birth years, ZIP codes, and friendship lists.
- `posts.txt` stores message IDs, messages, owner IDs, like counts, privacy, and incoming-post authors.

These files are required for the sample network and are modified when the application saves changes. Back up both files before running persistence operations.

## Data and Privacy Notes

The project contains 152 sample users and 411 posts. `users.txt` includes names, birth years, ZIP codes, and friendship lists; `posts.txt` contains post text and incoming-post authors. No email addresses, phone numbers, or credentials were detected in a basic text scan. Because names, birth years, and ZIP codes can be sensitive or identifying when connected to real people, replace or anonymize any real-world entries before public release.

## Notes

The project does not include authentication, passwords, encryption, or a database. Names and profile data in the text files are sample data and should be reviewed before uploading or sharing the repository.
