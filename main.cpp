#include <sstream>
#include <algorithm>

#include "AVL.h"
#include "functions.h"
using namespace std;



int main(){
    unordered_map<string , unordered_set<string>> graph;
    unordered_map<string , AVL<pair<int , string>>*> posts;
    
    time_t global; time(&global);

    string line;
    while(getline(cin, line)){
        if (line.empty()) continue;

        stringstream ss(line);
        string command;
        ss >> command;

        transform(command.begin(), command.end(), command.begin(), ::tolower);

        if (command == "end") {
            cout << "Exiting SocialNet Simulator.\n";
            break;
        }
        else if (command == "add_user") { 
            string username;
            if (!(ss >> username)) {
                cout << "Error: Missing username for ADD_USER\n";
                continue;
            }
            transform(username.begin(), username.end(), username.begin(), ::tolower);

            if (graph.count(username)) {
                cout << "Error: User '" << username << "' already exists.\n";
            } 
            else {
                add_user(graph, username);
                posts[username] = new AVL<pair<int, string>>; 
                cout << "User '" << username << "' added.\n";
            }
        } 

        else if (command == "add_friend") {
            string u1, u2;
            if (!(ss >> u1 >> u2)) {
                cout << "Error: Missing usernames for ADD_FRIEND\n";
                continue;
            }
            transform(u1.begin(), u1.end(), u1.begin(), ::tolower);
            transform(u2.begin(), u2.end(), u2.begin(), ::tolower);

            if (!graph.count(u1)) {
                cout << "Error: User '" << u1 << "' not found.\n";
            } 
            else if (!graph.count(u2)) {
                cout << "Error: User '" << u2 << "' not found.\n";
            } 
            else if (u1 == u2) {
                cout << "Error: Cannot add self as friend.\n";
            } 
            else if (graph[u1].count(u2)) {
                cout << "Error: Users '" << u1 << "' and '" << u2 << "' are already friends.\n";
            } 
            else {
                add_friend(graph, u1, u2);
                cout << "Friendship added between '" << u1 << "' and '" << u2 << "'.\n";
            }
        } 

        else if (command == "list_friends") {
            string username;
            if (!(ss >> username)) {
                cout << "Error: Missing username for LIST_FRIENDS\n";
                continue;
            }
            transform(username.begin(), username.end(), username.begin(), ::tolower);

            if (!graph.count(username)) {
                cout << "Error: User '" << username << "' not found.\n";
            } 
            else {
                cout << "Friends of '" << username << "':\n";
                list_friends(graph, username); 
            }
        }

        else if (command == "suggest_friends") {
            string username, n_str;
            int n;
            if (!(ss >> username >> n_str)) {
                cout << "Error: Missing arguments for SUGGEST_FRIENDS\n";
                continue;
            }
            transform(username.begin(), username.end(), username.begin(), ::tolower);

            if (!graph.count(username)) {
                cout << "Error: User '" << username << "' not found.\n";
                continue;
            }

            try {
                n = stoi(n_str);
                if (n > 0) { 
                    cout << "Friend suggestions for '" << username << "':\n";
                    suggest_friends(graph, username, n);
                }
            } catch (const exception& e) {
                cout << "Error: Invalid number '" << n_str << "' for N.\n";
            }
        }

        else if (command == "degrees_of_separation") {
            string u1, u2;
            if (!(ss >> u1 >> u2)) {
                cout << "Error: Missing usernames for DEGREES_OF_SEPARATION\n";
                continue;
            }
            transform(u1.begin(), u1.end(), u1.begin(), ::tolower);
            transform(u2.begin(), u2.end(), u2.begin(), ::tolower);

            if (!graph.count(u1)) {
                cout << "Error: User '" << u1 << "' not found.\n";
            } 
            else if (!graph.count(u2)) {
                cout << "Error: User '" << u2 << "' not found.\n";
            } 
            else if (u1 == u2) {
                cout << "Degrees of separation: 0\n";
            } 
            else {
                int degrees = degree_of_seperation(graph, u1, u2);
                cout << "Degrees of separation between '" << u1 << "' and '" << u2 << "': " << degrees << "\n"; // [cite: 25]
            }
        }
        else if (command == "add_post") {
            string username;
            if (!(ss >> username)) {
                cout << "Error: Missing username for ADD_POST\n";
                continue;
            }
            transform(username.begin(), username.end(), username.begin(), ::tolower);

            if (!graph.count(username)) {
                cout << "Error: User '" << username << "' not found.\n";
                continue;
            }
            string post_content;
            getline(ss, post_content); 
            size_t start = post_content.find_first_not_of(" \t");
            if (start != string::npos) {
                post_content = post_content.substr(start);
                add_post(global, post_content, posts[username]);
                cout << "Post added for user '" << username << "'.\n";
            }
            else {
                cout << "Error: Post Content can't be empty.\n";
            }
        }

        else if (command == "output_posts") { 
            string username, n_str;
            int n;
            if (!(ss >> username >> n_str)) {
                cout << "Error: Missing arguments for OUTPUT_POSTS\n";
                continue;
            }
            transform(username.begin(), username.end(), username.begin(), ::tolower);

            if (!graph.count(username)) {
                cout << "Error: User '" << username << "' not found.\n";
                continue;
            }

            try {
                n = stoi(n_str);
                cout << "Posts for user '" << username << "':\n";
                output_post(posts[username], n); 
            } 
            catch (const exception& e) {
                cout << "Error: Invalid number '" << n_str << "' for N.\n";
            }
        }

        else {
            cout << "Error: Unknown command '" << command << "'.\n";
        }
    }
    for (auto const& [key, val] : posts) {
        delete val;
    }
    return 0;
}