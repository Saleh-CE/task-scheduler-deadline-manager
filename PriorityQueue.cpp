#include "PriorityQueue.h"
#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

PriorityQueue::PriorityQueue() {}

PriorityQueue::~PriorityQueue() {
    heap.clear();
}

void PriorityQueue::insert(Task* task) {
    heap.push_back(task);
    int index = heap.size() - 1;
    heapifyUp(index);
}

void PriorityQueue::heapifyUp(int index) {
    while (index > 0 && heap[parent(index)]->getPriority() < heap[index]->getPriority()) {
        swap(heap[index], heap[parent(index)]);
        index = parent(index);
    }
}

Task* PriorityQueue::extractMax() {
    if (isEmpty()) return nullptr;
    Task* result = heap[0];
    heap[0] = heap.back();
    heap.pop_back();
    if (!isEmpty()) heapifyDown(0);
    return result;
}

void PriorityQueue::heapifyDown(int index) {
    int maxIndex = index;
    int l = leftChild(index);
    int r = rightChild(index);

    if (l < heap.size() && heap[l]->getPriority() > heap[maxIndex]->getPriority())
        maxIndex = l;
    if (r < heap.size() && heap[r]->getPriority() > heap[maxIndex]->getPriority())
        maxIndex = r;

    if (index != maxIndex) {
        swap(heap[index], heap[maxIndex]);
        heapifyDown(maxIndex);
    }
}

Task* PriorityQueue::peek() {
    if (isEmpty()) return nullptr;
    return heap[0];
}

bool PriorityQueue::isEmpty() { return heap.empty(); }

void PriorityQueue::printHeapStructure() {
    if (isEmpty()) {
        cout << " (Heap is empty)" << endl;
        return;
    }
    for (Task* t : heap) {
        cout << "[" << t->getPriority() << ": " << t->getId() << "] ";
    }
    cout << endl;
}