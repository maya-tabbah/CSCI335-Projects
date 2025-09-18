#ifndef MAXHEAP_HPP
#define MAXHEAP_HPP

#include <vector>
#include <stdexcept>

template <typename T>
class MaxHeap
{
private:
    std::vector<T> heap;

    void percolateUp(int index);
    void percolateDown(int index);

public:
    void insert(const T& item);
    T deleteMax();
    bool isEmpty() const;
};

#include "MaxHeap.cpp" // Include template implementation

#endif
