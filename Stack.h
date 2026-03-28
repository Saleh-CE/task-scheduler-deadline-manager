#ifndef STACK_H
#define STACK_H

#include "Task.h"
#include <iostream>

using namespace std;

struct StackNode {
    Task* data;
    StackNode* next;

    StackNode(Task* task) : data(task), next(nullptr) {}
};

class TaskHistoryStack {
private:
    StackNode* top;

public:
    TaskHistoryStack();
    ~TaskHistoryStack();

    void push(Task* task);
    Task* pop();

    bool isEmpty() const;
    void printStack() const;
};

#endif