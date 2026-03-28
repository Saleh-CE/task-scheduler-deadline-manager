#include "Task.h"
#include <iostream>
#include <string>

using namespace std;

Task::Task(string id, string desc, int prio, string date) {
    this->id = id;
    this->description = desc;
    this->priority = prio;
    this->deadline = date;
}

string Task::getId() const { return id; }
string Task::getDescription() const { return description; }
int Task::getPriority() const { return priority; }
string Task::getDeadline() const { return deadline; }

void Task::setPriority(int p) {
    if (p < 0) p = 0;
    if (p > 100) p = 100;
    this->priority = p;
}

void Task::setDescription(string d) {
    this->description = d;
}

void Task::printDetails() const {
    cout << "------------------------------------------------" << endl;
    cout << " ID:        " << id << endl;
    cout << " Priority:  " << priority << "/100%" << endl;
    cout << " Deadline:  " << deadline << endl;
    cout << " Task:      " << description << endl;
    cout << "------------------------------------------------" << endl;
}

string Task::toString() const {
    return id + "|" + to_string(priority) + "|" + deadline + "|" + description;
}