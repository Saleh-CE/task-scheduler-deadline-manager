#ifndef TASK_H
#define TASK_H

#include <string>

using namespace std;

class Task {
private:
    string id;
    string description;
    int priority;
    string deadline; 

public:
    Task(string id, string desc, int prio, string date);
    
    string getId() const;
    string getDescription() const;
    int getPriority() const;
    string getDeadline() const;

    void setPriority(int p);
    void setDescription(string d);
    void printDetails() const;
    string toString() const; 
};

#endif