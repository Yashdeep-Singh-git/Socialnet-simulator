#ifndef AVL_hpp
#define AVL_hpp


#include <vector>
#include <iostream>
using namespace std;


template <typename T>
struct node {
    node<T>* right;
    node<T>* left;
    T val;
    int height;

    node() : right(nullptr), left(nullptr), val(), height(0) {}
    node(T v) : right(nullptr), left(nullptr), val(v), height(0) {}

    int h(node<T>* n) {
        if (n) return n->height;
        return -1;
    }
    int balance() {
        return (h(right) - h(left));
    }
    void fix_height() {
        this->height = std::max(h(right), h(left)) + 1;
    }
};

template <typename T>
class AVL {
private:
    node<T>* root;

    node<T>* _insert(node<T>* root, T in) {
        if (root == nullptr) {
            node<T>* temp = new node<T>(in);
            return temp;
        }
        if (root->val < in) root->right = _insert(root->right, in);
        else root->left = _insert(root->left, in);
        root->fix_height();
        root = _balance_height(root);
        return root;
    }

    node<T>* _del(node<T>* root, T val) {
        if (root == nullptr) return root;
        if (root->val == val) {
            if (root->right == nullptr && root->left == nullptr) {
                delete root;
                return nullptr;
            }
            if (root->right == nullptr) {
                node<T>* out = root->left;
                delete root;
                return out;
            }
            if (root->left == nullptr) {
                node<T>* out = root->right;
                delete root;
                return out;
            }
            node<T>* succ = _min_node(root->right);
            root->val = succ->val;
            root->right = _del(root->right, succ->val);
        }
        else if (root->val > val) root->left = _del(root->left, val);
        else root->right = _del(root->right, val);
        root->fix_height();
        root = _balance_height(root);
        return root;
    }

    node<T>* _rotate_right(node<T>* root) {
        node<T>* temp = root->left;
        root->left = root->left->right;
        temp->right = root;
        temp->right->fix_height();
        temp->fix_height();
        return temp;
    }
    node<T>* _rotate_left(node<T>* root) {
        node<T>* temp = root->right;
        root->right = root->right->left;
        temp->left = root;
        root->fix_height();
        temp->fix_height();
        return temp;
    }
    node<T>* _min_node(node<T>* root) {
        if (root->left) return _min_node(root->left);
        return root;
    }
    node<T>* _balance_height(node<T>* root) {
        if (root == nullptr) return root;
        if (std::abs(root->balance()) <= 1) return root;

        if (root->balance() == -2) {
            if (root->left->balance() == 1) {
                root->left = _rotate_left(root->left);
            }
            root = _rotate_right(root);
            return root;
        }
        if (root->right->balance() == -1) {
            root->right = _rotate_right(root->right);
        }
        root = _rotate_left(root);
        return root;
    }

    void _delete(node<T>* root) {
        if (!root) return;
        _delete(root->left); _delete(root->right);
        delete root;
    }

    void _inorder(node<T>* root) {
        if (!root) return;
        _inorder(root->left);
        cout << root->val << "\n";
        _inorder(root->right);
    }
    void _inorder_len(node<T>* root , vector<T> &out , int &ct){
        if (!ct || !root) return;
        _inorder_len(root->left , out , ct);
        if (!ct) return;
        out.push_back(root->val); ct--;
        _inorder_len(root->right , out , ct);
    }
    void _check_imbalance(node<T>* root) {
        if (!root) return;
        _check_imbalance(root->left);
        if (std::abs(root->balance()) >= 2) {
            cout << "imbalance at " << root->val << "\n";
        }
        _check_imbalance(root->right);
    }
    bool _present(node<T>* root , T check){
        if (!root) return 0;
        if (root->val == check) return 1;
        if (root->val > check) return _present(root->left , check);
        return _present(root->right, check);
    }

public:
    AVL() : root(nullptr) {}
    AVL(T val) { root = new node<T>(val); }
    ~AVL() {
        _delete(root);
    }
    void insert(T x) {
        root = _insert(root, x);
    }
    void del(T x) {              
        root = _del(root, x);
    }
    void inorder() {
        _inorder(root);
    }
    void check_imbalance() {
        _check_imbalance(root);
    }
    bool check(T check){
        return _present(root , check);
    }
    vector<T> inorder_len(int n){
        vector<T> out;
        _inorder_len(root , out , n);
        return out;
    }
};


#endif