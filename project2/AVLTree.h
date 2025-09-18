#ifndef AVLTREE_H
#define AVLTREE_H

#include <string>
#include <iostream>

struct AVLNode
{
    std::string key;
    std::string value;
    AVLNode* left;
    AVLNode* right;
    int height;

    AVLNode(const std::string& k, const std::string& v) : key(k), value(v), left(nullptr), right(nullptr), height(1) {}
};

class AVLTree
{
private:
    AVLNode* root;

    //helpers
    int getHeight(AVLNode* node);
    int getBalance(AVLNode* node);
    void updateHeight(AVLNode* node);
    AVLNode* rotateRight(AVLNode* y);
    AVLNode* rotateLeft(AVLNode* x);
    AVLNode* insertHelper(AVLNode* node, const std::string& key, const std::string& value);
    AVLNode* searchHelper(AVLNode* node, const std::string& key);
    AVLNode* deleteHelper(AVLNode* node, const std::string& key);
    AVLNode* findMin(AVLNode* node);
    void displayHelper(AVLNode* node, int depth);
    void destroyTree(AVLNode* node);

public:
    AVLTree();
    ~AVLTree();

    void insert(const std::string& key, const std::string& value);
    std::string* search(const std::string& key);
    void deleteKey(const std::string& key);
    void display(int depth = 0);
    bool isEmpty();
};

#endif