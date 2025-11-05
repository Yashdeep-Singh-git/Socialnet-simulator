#ifndef functions_hpp
#define functions_hpp

#include "AVL.h"
#include <unordered_map>
#include <string>
#include <unordered_set>
#include <queue>
#include <iostream>
#include <ctime>

using namespace std;

void add_user(unordered_map<string , unordered_set<string>> &graph , string u){
    graph[u] = unordered_set<string> {};
}
void add_friend(unordered_map<string , unordered_set<string>> &graph , string u1 , string u2){
    graph[u1].insert(u2);
    graph[u2].insert(u1);
}
void list_friends(unordered_map<string , unordered_set<string>> &graph , string u){
    AVL<string> temp;
    for (auto x:graph[u]) temp.insert(x);
    temp.inorder();
}

int degree_of_seperation(unordered_map<string , unordered_set<string>> &graph , string u1 , string u2){
    queue<string> qu;
    AVL<string> vis;
    qu.push(u1); 
    vis.insert(u1);
    int len = 1;
    while(!qu.empty()){
        int temp = qu.size();
        for (int i=0; i<temp; i++){
            string ts = qu.front();
            qu.pop();
            for (auto x: graph[ts]){
                if (x==u2) return len;
                else if (!vis.check(x)) {
                    qu.push(x);
                    vis.insert(x);
                }
            }
        }
        len++;
    }
    return -1;
}

void suggest_friends(unordered_map<string , unordered_set<string>> &graph , string u , int n){
    unordered_map<string , int> freq;
    for (auto x:graph[u]){
        for (auto y:graph[x]) if (y!=u && !graph[u].count(y)) freq[y]++;
    }
    AVL<pair<int,string>> freq_name;
    for (auto x:freq){
        freq_name.insert({-x.second , x.first});
    }
    vector<pair<int , string>> ans = freq_name.inorder_len(n);
    for (int i=0 ; i<ans.size(); i++){
        cout << i << ") " << ans[i].second << "\n";
    }
}
void add_post(time_t global , string content , AVL<pair<int , string>>* tree){
    time_t cur_time;
    time(&cur_time);
    int dif = global-cur_time;
    tree->insert({dif , content});
}
void output_post(AVL<pair<int , string>> *tree , int n){
    if (n==-1) n = INT_MAX;
    vector<pair<int , string>> out = tree->inorder_len(n);
    for (int i=0; i<out.size(); i++){
        cout << i+1 << ") " << out[i].second << "\n";
    }
}

#endif