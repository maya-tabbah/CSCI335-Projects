#ifndef HASHTABLE_H
#define HASHTABLE_H

#include "AVLTree.h"
#include <vector>
#include <functional>

class HashTable
{
private:
    std::vector<AVLTree*> buckets;
    size_t tableSize;
    std::hash<std::string> hasher;

    size_t hashFunction(const std::string& key);

public:
    HashTable(size_t size = 10);
    ~HashTable();

    void insert(const std::string& key, const std::string& value);
    std::string* search(const std::string& key);
    void deleteKey(const std::string& key);
    void display();
    size_t getSize() const;
};

#endif