#include "HashTable.h"
#include <iostream>
#include <iomanip>

HashTable::HashTable(size_t size) : tableSize(size)
{
    buckets.resize(tableSize);
    for (size_t i = 0; i < tableSize; ++i)
    {
        buckets[i] = new AVLTree();
    }
}

HashTable::~HashTable()
{
    for (AVLTree* tree : buckets)
  {
        delete tree;
    }
}

size_t HashTable::hashFunction(const std::string& key)
{
    return hasher(key) % tableSize;
}

void HashTable::insert(const std::string& key, const std::string& value)
{
    size_t index = hashFunction(key);
    buckets[index]->insert(key, value);
}

std::string* HashTable::search(const std::string& key)
{
    size_t index = hashFunction(key);
    return buckets[index]->search(key);
}

void HashTable::deleteKey(const std::string& key)
{
    size_t index = hashFunction(key);
    buckets[index]->deleteKey(key);
}

void HashTable::display()
{
    std::cout << "Hash Table Contents:" << std::endl;
    std::cout << "===================" << std::endl;

    for (size_t i = 0; i < tableSize; ++i)
    {
        std::cout << "Bucket " << i << ":" << std::endl;
        if (buckets[i]->isEmpty())
        {
            std::cout << "    [Empty]" << std::endl;
        }
        else
        {
            buckets[i]->display(1);
        }
        std::cout << std::endl;
    }
}

size_t HashTable::getSize() const
{
    return tableSize;
}