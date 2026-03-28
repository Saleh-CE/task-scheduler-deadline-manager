#ifndef PRIORITYQUEUE_H
#define PRIORITYQUEUE_H

#include "Task.h"
#include <vector>

using namespace std;

class PriorityQueue {
private:
    vector<Task*> heap;

    int parent(int i) { return (i - 1) / 2; }
    int leftChild(int i) { return (2 * i) + 1; }
    int rightChild(int i) { return (2 * i) + 2; }
    void heapifyUp(int index);
    void heapifyDown(int index);

public:
    PriorityQueue();
    ~PriorityQueue(); 

    void insert(Task* task);
    Task* extractMax();
    Task* peek();
    bool isEmpty();
    int size() { return heap.size(); }
    void printHeapStructure();
};

#endif