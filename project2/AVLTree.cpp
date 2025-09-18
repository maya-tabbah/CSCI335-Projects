#include "AVLTree.h"
#include <algorithm>
#include <iomanip>

AVLTree::AVLTree() : root(nullptr) {}

AVLTree::~AVLTree()
{
    destroyTree(root);
}

void AVLTree::destroyTree(AVLNode* node)
{
    if (node != nullptr)
      {
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
}

int AVLTree::getHeight(AVLNode* node)
{
    return node ? node->height : 0;
}

int AVLTree::getBalance(AVLNode* node)
{
    return node ? getHeight(node->left) - getHeight(node->right) : 0;
}

void AVLTree::updateHeight(AVLNode* node)
{
    if (node)
  {
        node->height = 1 + std::max(getHeight(node->left), getHeight(node->right));
    }
}

AVLNode* AVLTree::rotateRight(AVLNode* y)
{
    AVLNode* x = y->left;
    AVLNode* T2 = x->right;

    //perform rotation
    x->right = y;
    y->left = T2;

    //update heights
    updateHeight(y);
    updateHeight(x);

    return x;
}

AVLNode* AVLTree::rotateLeft(AVLNode* x)
{
    AVLNode* y = x->right;
    AVLNode* T2 = y->left;

    // Perform rotation
    y->left = x;
    x->right = T2;

    // Update heights
    updateHeight(x);
    updateHeight(y);

    return y;
}

AVLNode* AVLTree::insertHelper(AVLNode* node, const std::string& key, const std::string& value)
{
    // standard BST insertion
    if (node == nullptr)
    {
        return new AVLNode(key, value);
    }

    if (key < node->key)
    {
        node->left = insertHelper(node->left, key, value);
    } else if (key > node->key)
    {
        node->right = insertHelper(node->right, key, value);
    } else {
        //key already exists, update value
        node->value = value;
        return node;
    }

    // Update height
    updateHeight(node);

    //get balance factor
    int balance = getBalance(node);

    // left Left Case
    if (balance > 1 && key < node->left->key)
    {
        return rotateRight(node);
    }

    //Right right case
    if (balance < -1 && key > node->right->key)
    {
        return rotateLeft(node);
    }

    // left right case
    if (balance > 1 && key > node->left->key)
    {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    //right left case
    if (balance < -1 && key < node->right->key)
    {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

AVLNode* AVLTree::searchHelper(AVLNode* node, const std::string& key)
{
    if (node == nullptr || node->key == key)
  {
        return node;
    }

    if (key < node->key) {
        return searchHelper(node->left, key);
    } else {
        return searchHelper(node->right, key);
    }
}

AVLNode* AVLTree::findMin(AVLNode* node)
{
    while (node->left != nullptr)
  {
        node = node->left;
    }
    return node;
}

AVLNode* AVLTree::deleteHelper(AVLNode* node, const std::string& key)
{
    if (node == nullptr)
  {
        return node;
    }

    if (key < node->key)
    {
        node->left = deleteHelper(node->left, key);
    } else if (key > node->key) {
        node->right = deleteHelper(node->right, key);
    }
    else
    {
        // Node to be deleted found
        if (node->left == nullptr || node->right == nullptr)
        {
            AVLNode* temp = node->left ? node->left : node->right;

            if (temp == nullptr)
            {
                temp = node;
                node = nullptr;
            } else
            {
                *node = *temp;
            }
            delete temp;
        }
        else
        {
            AVLNode* temp = findMin(node->right);
            node->key = temp->key;
            node->value = temp->value;
            node->right = deleteHelper(node->right, temp->key);
        }
    }

    if (node == nullptr) {
        return node;
    }

    //update height
    updateHeight(node);

    //get balance factor
    int balance = getBalance(node);

    // ll Case
    if (balance > 1 && getBalance(node->left) >= 0)
    {
        return rotateRight(node);
    }

    // lr Case
    if (balance > 1 && getBalance(node->left) < 0)
    {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    // rr Case
    if (balance < -1 && getBalance(node->right) <= 0)
    {
        return rotateLeft(node);
    }

    // rl Case
    if (balance < -1 && getBalance(node->right) > 0)
    {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

void AVLTree::displayHelper(AVLNode* node, int depth)
{
    if (node != nullptr)
  {
        displayHelper(node->right, depth + 1);
        std::cout << std::setw(depth * 4) << "" << node->key << " -> " << node->value << std::endl;
        displayHelper(node->left, depth + 1);
    }
}

void AVLTree::insert(const std::string& key, const std::string& value)
{
    root = insertHelper(root, key, value);
}

std::string* AVLTree::search(const std::string& key)
{
    AVLNode* result = searchHelper(root, key);
    return result ? &(result->value) : nullptr;
}

void AVLTree::deleteKey(const std::string& key)
{
    root = deleteHelper(root, key);
}

void AVLTree::display(int depth)
{
    if (root == nullptr)
  {
        std::cout << std::setw(depth * 4) << "" << "[Empty]" << std::endl;
    } else
    {
        displayHelper(root, depth);
    }
}

bool AVLTree::isEmpty()
{
    return root == nullptr;
}