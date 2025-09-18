#include "MaxHeap.hpp"

template <typename T>
void MaxHeap<T>::insert(const T& item)
{
    heap.push_back(item);
    percolateUp(heap.size() - 1);
}

template <typename T>
T MaxHeap<T>::deleteMax()
{
    if (isEmpty()) throw std::runtime_error("Heap is empty!");
    T maxItem = heap[0];
    heap[0] = heap.back();
    heap.pop_back();
    percolateDown(0);
    return maxItem;
}

template <typename T>
bool MaxHeap<T>::isEmpty() const
{
    return heap.empty();
}

template <typename T>
void MaxHeap<T>::percolateUp(int index)
{
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (heap[index] > heap[parent]) {
            std::swap(heap[index], heap[parent]);
            index = parent;
        }
        else break;
    }
}

template <typename T>
void MaxHeap<T>::percolateDown(int index)
{
    int size = heap.size();
    while (2 * index + 1 < size) {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int largest = index;

        if (heap[left] > heap[largest]) largest = left;
        if (right < size && heap[right] > heap[largest]) largest = right;

        if (largest != index) {
            std::swap(heap[index], heap[largest]);
            index = largest;
        }
        else break;
    }
}
