#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "PriorityQueue.h"
#include "HashTable.h"
#include "Task.h"
#include "Stack.h" 
#include <vector>
#include <string>

using namespace std;

class Scheduler {
private:
    PriorityQueue pq;
    HashTable ht;
    TaskHistoryStack historyStack;
    vector<Task*> allTasks;

    void rebuildHeap();

public:
    Scheduler();
    ~Scheduler();

    void addTask(string id, string desc, int priority, string deadline);
    void getNextTask(); 
    
    bool completeTaskByID(string id); 
    
    void undoLastCompletion(); 
    
    Task* getTask(string id); 
    
    void findTask(string id);
    
    bool editTask(string id, int newPriority, string newDescription);
    
    bool deleteTask(string id); 
    
    void listAllTasks();
    void saveToFile(string filename);
    void loadFromFile(string filename);
};

#endif