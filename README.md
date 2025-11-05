# SocialNet Simulator

A command-line simulator for a social network's backend services implementing core data structures and algorithms.

## Project Overview

**SocialNet** is a C++ application that demonstrates the practical application of **AVL Trees** and **Graph data structures** to build a functional social network system. The simulator supports user management, friendship connections, friend recommendations, and content management with time-based post retrieval.

## System Architecture

The project uses the following core data structures:

- **Graph (Adjacency List)**: Represents the social network where vertices are users and edges represent bidirectional friendships
- **AVL Tree (Binary Search Tree)**: Efficiently stores user posts sorted by creation time in reverse chronological order
- **HashMap**: Maps usernames to their corresponding graph nodes and post trees

### Key Design Decisions

- All data structures are implemented from scratch (no STL containers for trees/graphs)
- C++ Standard Library is used only for HashMaps/Dictionaries and standard utilities
- Case-insensitive username handling
- Time-based post ordering using system timestamps

## Project Structure

```
.
├── AVL.h          # AVL Tree template class implementation
├── functions.h    # Core social network operation functions
├── main.cpp       # Main program with command parser and event loop
└── run.sh         # Compilation and execution script
```

### File Descriptions

**AVL.h**
- Generic AVL Tree template class with self-balancing capabilities
- Implements standard BST operations: insert, delete, search
- Includes tree rebalancing with rotations (left, right, left-right, right-left)
- Supports in-order traversal with optional result limiting

**functions.h**
- `add_user()`: Adds a new user to the social network
- `add_friend()`: Establishes bidirectional friendship
- `list_friends()`: Lists user's friends in alphabetical order
- `suggest_friends()`: Recommends friends-of-friends using frequency-based ranking
- `degree_of_seperation()`: Computes shortest friendship path using BFS
- `add_post()`: Creates a timestamped post for a user
- `output_post()`: Retrieves recent posts in reverse chronological order

**main.cpp**
- Command-line interface with input parsing
- Main event loop processing user commands
- Implements user input validation and error handling
- Manages memory for dynamic data structures

## Building and Running

### Prerequisites

- C++17 compatible compiler (g++ recommended)
- Unix-like environment (Linux, macOS, or WSL on Windows)
- Bash shell

### Compilation

**Method 1: Using the provided script**

```bash
bash run.sh
```

The script will compile and automatically run the program.

**Method 2: Manual compilation**

```bash
g++ -std=c++17 -O2 main.cpp -o main
./main
```

### Running the Program

After compilation, the simulator starts an interactive command-line interface. Enter commands following the syntax below, and type `END` to exit.

```bash
./main
```

## Command Reference

### Social Network Operations

#### ADD_USER
```
ADD_USER <username>
```
Adds a new user to the network with no friends or posts.

**Example:**
```
ADD_USER alice
ADD_USER bob
```

#### ADD_FRIEND
```
ADD_FRIEND <username1> <username2>
```
Establishes a bidirectional friendship between two existing users.

**Example:**
```
ADD_FRIEND alice bob
```

**Error Handling:**
- Reports error if either user doesn't exist
- Prevents self-friending
- Detects existing friendships

#### LIST_FRIENDS
```
LIST_FRIENDS <username>
```
Prints all friends of a user in alphabetical order.

**Example:**
```
LIST_FRIENDS alice
```

#### SUGGEST_FRIENDS
```
SUGGEST_FRIENDS <username> <N>
```
Recommends up to N new friends who are "friends of a friend" but not already connected.

**Ranking Logic:**
- Primary: Sorted by number of mutual connections (descending)
- Secondary: Alphabetical order for ties

**Example:**
```
SUGGEST_FRIENDS alice 5
```

**Edge Cases:**
- If N = 0, outputs nothing
- If fewer than N candidates exist, lists all available
- Doesn't suggest already existing friends

#### DEGREES_OF_SEPARATION
```
DEGREES_OF_SEPARATION <username1> <username2>
```
Calculates the shortest path length between two users using Breadth-First Search (BFS).

**Example:**
```
DEGREES_OF_SEPARATION alice bob
```

**Output:**
- Returns path length if connected
- Returns -1 if no path exists
- Returns 0 if both usernames are identical

### User Content Operations

#### ADD_POST
```
ADD_POST <username> "<post_content>"
```
Creates a timestamped post for a user. Post content must be enclosed in double quotes.

**Example:**
```
ADD_POST alice "Hello World!"
ADD_POST bob "First post on SocialNet"
```

**Notes:**
- Post timestamp is automatically captured at creation time
- Empty post content is rejected
- Post content can contain spaces and special characters

#### OUTPUT_POSTS
```
OUTPUT_POSTS <username> <N>
```
Retrieves and displays the most recent N posts by a user in reverse chronological order (newest first).

**Example:**
```
OUTPUT_POSTS alice 3
OUTPUT_POSTS bob -1
```

**Parameters:**
- N > 0: Display N most recent posts
- N = -1: Display all posts
- If fewer than N posts exist, displays all available posts

### System Commands

#### END
```
END
```
Terminates the program cleanly and deallocates all resources.

## Operational Examples

### Setting Up a Social Network

```
ADD_USER alice
ADD_USER bob
ADD_USER charlie
ADD_FRIEND alice bob
ADD_FRIEND bob charlie
```

### Managing Content

```
ADD_POST alice "Good morning everyone!"
ADD_POST alice "Just finished my CS project!"
ADD_POST bob "Excited for the weekend!"
OUTPUT_POSTS alice -1
```

### Finding Connections

```
LIST_FRIENDS alice
SUGGEST_FRIENDS alice 2
DEGREES_OF_SEPARATION alice charlie
```

## Key Implementation Details

### Username Handling
- All usernames are converted to lowercase for case-insensitive comparison
- Ensures consistency (e.g., "Alice", "ALICE", and "alice" are identical)

### Time Management
- Posts are timestamped with system time at creation
- Stored in AVL Tree using time differences (negative values for recency)
- Most recent posts appear first in output


## Error Handling

The program includes comprehensive error checking for:

- **Missing or invalid commands**: Displays usage errors
- **Non-existent users**: Reports "User not found"
- **Invalid parameters**: Validates numeric inputs and argument counts
- **Duplicate friendships**: Prevents re-adding existing connections
- **Self-friending**: Rejects attempts to befriend oneself
- **Empty posts**: Rejects posts with no content
- **Invalid user combinations**: Checks for valid friendship pairs

