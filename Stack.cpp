#include "Stack.h"
#include <iostream>

using namespace std;

TaskHistoryStack::TaskHistoryStack() : top(nullptr) {}

TaskHistoryStack::~TaskHistoryStack() {
    StackNode* current = top;
    while (current != nullptr) {
        StackNode* next = current->next;
        delete current;
        current = next;
    }
    top = nullptr;
}

void TaskHistoryStack::push(Task* task) {
    StackNode* newNode = new StackNode(task);
    newNode->next = top;
    top = newNode;
}

Task* TaskHistoryStack::pop() {
    if (isEmpty()) {
        return nullptr;
    }

    StackNode* temp = top;
    Task* data = temp->data;
    top = top->next;
    delete temp;

    return data;
}

bool TaskHistoryStack::isEmpty() const {
    return top == nullptr;
}

void TaskHistoryStack::printStack() const {
    StackNode* current = top;
    int count = 0;
    cout << "--- Undo Stack (LIFO) ---" << endl;
    while (current != nullptr) {
        cout << "  [" << ++count << "] " << current->data->getId() 
                  << " (Prio: " << current->data->getPriority() << ")" << endl;
        current = current->next;
    }
    cout << "-------------------------" << endl;
}