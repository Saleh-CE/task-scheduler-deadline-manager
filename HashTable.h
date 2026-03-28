#ifndef HASHTABLE_H
#define HASHTABLE_H

#include "Task.h"
#include <string>

using namespace std;

struct HashNode {
    string key;
    Task* value;
    HashNode* next;

    HashNode(string k, Task* v) : key(k), value(v), next(nullptr) {}
};

class HashTable {
private:
    HashNode** table;
    int tableSize;
    int count;
    unsigned int hashFunction(string key);

public:
    HashTable(int size = 101);
    ~HashTable();
    void insert(string key, Task* task);
    Task* search(string key);
    bool remove(string key);
    int getCount() { return count; }
    void printTable();
};

#endif