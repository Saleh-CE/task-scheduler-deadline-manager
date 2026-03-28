#include "Scheduler.h"
#include "Utils.h"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <vector>
#include <string>

using namespace std;

Scheduler::Scheduler() : ht(101) {}

Scheduler::~Scheduler() {
    for (Task* t : allTasks) delete t;
    allTasks.clear();
}

void Scheduler::rebuildHeap() {
    vector<Task*> remainingTasks;
    
    for (Task* t : allTasks) {
        if (ht.search(t->getId()) != nullptr) {
            remainingTasks.push_back(t);
        }
    }
    
    while (!pq.isEmpty()) {
        pq.extractMax(); 
    }

    for (Task* t : remainingTasks) {
        pq.insert(t);
    }
}


void Scheduler::addTask(string id, string desc, int priority, string deadline) {
    if (ht.search(id) != nullptr) {
        cout << "Error: Task ID '" << id << "' already exists!" << endl;
        return;
    }
    Task* newTask = new Task(id, desc, priority, deadline);
    allTasks.push_back(newTask);
    pq.insert(newTask);
    ht.insert(id, newTask);
    cout << "Task added successfully." << endl;
}

void Scheduler::getNextTask() {
    if (pq.isEmpty()) {
        cout << "No tasks in the queue! Good job." << endl;
        return;
    }
    Task* top = pq.peek();
    cout << "\n>>> HIGHEST PRIORITY TASK (Recommended) <<<" << endl;
    top->printDetails();
}

bool Scheduler::completeTaskByID(string id) {
    Task* t = ht.search(id);
    if (t == nullptr) {
        return false;
    }

    ht.remove(id);
    historyStack.push(t);

    auto it = find(allTasks.begin(), allTasks.end(), t);
    if (it != allTasks.end()) {
        allTasks.erase(it);
    }
    
    rebuildHeap();

    cout << "\n[COMPLETED] Task: " << id << " manually finished." << endl;
    return true;
}

void Scheduler::undoLastCompletion() {
    if (historyStack.isEmpty()) {
        cout << "No recent completion to undo." << endl;
        return;
    }

    Task* undoneTask = historyStack.pop();
    
    allTasks.push_back(undoneTask);

    pq.insert(undoneTask);
    ht.insert(undoneTask->getId(), undoneTask);

    cout << "\n[UNDO SUCCESS] Task '" << undoneTask->getId() 
              << "' has been returned to the queue with Priority " 
              << undoneTask->getPriority() << "." << endl;
}

Task* Scheduler::getTask(string id) {
    return ht.search(id);
}


void Scheduler::findTask(string id) {
    Task* t = ht.search(id);
    if (t == nullptr) cout << "Task with ID '" << id << "' not found." << endl;
    else {
        cout << "Task Found:" << endl;
        t->printDetails();
    }
}

bool Scheduler::editTask(string id, int newPriority, string newDescription) {
    Task* t = ht.search(id);
    if (t == nullptr) {
        return false;
    }

    t->setPriority(newPriority);
    t->setDescription(newDescription);
    
    rebuildHeap();

    return true;
}

bool Scheduler::deleteTask(string id) {
    Task* t = ht.search(id);
    if (t == nullptr) {
        return false;
    }

    ht.remove(id);

    auto it = find(allTasks.begin(), allTasks.end(), t);
    if (it != allTasks.end()) {
        allTasks.erase(it);
    }
    
    delete t;
    
    rebuildHeap();

    return true;
}


void Scheduler::listAllTasks() { ht.printTable(); }

void Scheduler::saveToFile(string filename) {
    ofstream outFile(filename);
    if (!outFile.is_open()) {
        cout << "Error: Could not open file for writing." << endl;
        return;
    }
    int count = 0;
    for (Task* t : allTasks) {
        if (ht.search(t->getId()) != nullptr) {
            outFile << t->toString() << "\n";
            count++;
        }
    }
    outFile.close();
    cout << "Saved " << count << " tasks to " << filename << endl;
}

void Scheduler::loadFromFile(string filename) {
    ifstream inFile(filename);
    if (!inFile.is_open()) return;
    string line;
    int count = 0;
    while (getline(inFile, line)) {
        if (line.empty()) continue;
        vector<string> parts = Utils::split(line, '|');
        if (parts.size() >= 4) {
            addTask(parts[0], parts[3], stoi(parts[1]), parts[2]);
            count++;
        }
    }
    inFile.close();
    cout << "Loaded " << count << " tasks from " << filename << endl;
}