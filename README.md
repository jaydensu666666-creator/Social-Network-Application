# Social Network Application

A desktop social networking application built with C++ and Qt. It provides a sample network of **152 users and 407 posts**, with account creation, login, profiles, friendships, friend suggestions, and posts.

## Screenshots

<table>
	<tr>
		<td width="50%" align="center">
			<img src="screenshots/login.png" alt="Social Network login screen" width="100%"><br>
			<strong>Login</strong><br>Sign in or start a demo session.
		</td>
		<td width="50%" align="center">
			<img src="screenshots/profile.png" alt="Aled Montes profile with friends and posts" width="100%"><br>
			<strong>My profile</strong><br>Browse friends, suggestions, and recent posts.
		</td>
	</tr>
	<tr>
		<td width="50%" align="center">
			<img src="screenshots/search.png" alt="Search results for users" width="100%"><br>
			<strong>Search</strong><br>Find users with partial, case-insensitive search.
		</td>
		<td width="50%" align="center">
			<img src="screenshots/friend-profile.png" alt="A friend's profile" width="100%"><br>
			<strong>Friend profile</strong><br>Open a friend's profile and explore their network.
		</td>
	</tr>
</table>

## Features

- Log in to an existing sample user or create a new account
- View a user's friends and recent posts
- Add or delete friendships
- Search for users
- View suggested friends based on shared connections
- Create public posts or incoming posts when posting on another user's profile
- Hide private incoming posts from users viewing someone else's profile
- Persist users, friendships, and posts to text files
- Demo login using `Aled Montes`, with writable demo data isolated from repository files
- Partial, case-insensitive user search with selectable results
- Clear login and account-registration validation
- Logout and return-to-login support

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
git clone https://github.com/jaydensu666666-creator/Social-Network-Application.git
cd Social-Network-Application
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

## Quick Demo

1. Launch **Social Network**.
2. Click **Login as Demo User**. The app opens `Aled Montes`, a sample account with multiple friends and posts.
3. Search with `Aled`, `Gray`, or `Alysha`. Partial and case-insensitive matches open directly or appear in a selectable results list.
4. Select a friend in the friends table to open that profile.
5. View recent posts and friend suggestions on the demo user's profile.
6. Use **Add Friend**, **Delete Friend**, or **Add Post** to try interactions.
7. Demo changes are copied to the current user's application-data directory; the repository's `users.txt` and `posts.txt` remain unchanged.
8. Use **Log Out** to return to the login screen.

## File-Based Persistence

The application reads `users.txt` and `posts.txt` at startup and rewrites them after account creation, friendship changes, or post creation.

- `users.txt` stores the user count, IDs, names, birth years, ZIP codes, and friendship lists.
- `posts.txt` stores message IDs, messages, owner IDs, like counts, privacy, and incoming-post authors.

These files are required for the sample network. Normal account creation and interactions persist to the files in the application's data-file location. Demo sessions start with fresh copies in the user's application-data directory so demo changes do not modify the repository's sample files.

## Data and Privacy Notes

The sample data contains names, birth years, ZIP codes, friendship lists, and posts. No passwords, email addresses, or phone numbers are used by the app. Review the data before redistribution and replace any entries that might identify real people.

This is a local demo application; it does not provide password-based authentication, encryption, or a remote database.
