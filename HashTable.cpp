#include "HashTable.h"
#include <iostream>
#include <string>

using namespace std;

HashTable::HashTable(int size) {
    this->tableSize = size;
    this->count = 0;
    this->table = new HashNode*[tableSize];
    for (int i = 0; i < tableSize; i++) this->table[i] = nullptr;
}

HashTable::~HashTable() {
    for (int i = 0; i < tableSize; i++) {
        HashNode* entry = table[i];
        while (entry != nullptr) {
            HashNode* prev = entry;
            entry = entry->next;
            delete prev;
        }
    }
    delete[] table;
}

unsigned int HashTable::hashFunction(string key) {
    unsigned long hash = 5381;
    for (char c : key) hash = ((hash << 5) + hash) + c;
    return hash % tableSize;
}

void HashTable::insert(string key, Task* task) {
    unsigned int index = hashFunction(key);
    HashNode* entry = table[index];
    while (entry != nullptr) {
        if (entry->key == key) {
            entry->value = task; 
            return;
        }
        entry = entry->next;
    }
    HashNode* newNode = new HashNode(key, task);
    newNode->next = table[index];
    table[index] = newNode;
    count++;
}

Task* HashTable::search(string key) {
    unsigned int index = hashFunction(key);
    HashNode* entry = table[index];
    while (entry != nullptr) {
        if (entry->key == key) return entry->value;
        entry = entry->next;
    }
    return nullptr;
}

bool HashTable::remove(string key) {
    unsigned int index = hashFunction(key);
    HashNode* entry = table[index];
    HashNode* prev = nullptr;
    while (entry != nullptr) {
        if (entry->key == key) {
            if (prev == nullptr) table[index] = entry->next;
            else prev->next = entry->next;
            delete entry;
            count--;
            return true;
        }
        prev = entry;
        entry = entry->next;
    }
    return false;
}

void HashTable::printTable() {
    cout << "=== All Tasks  ===" << endl;
    bool empty = true;
    for (int i = 0; i < tableSize; i++) {
        HashNode* entry = table[i];
        while (entry != nullptr) {
            cout << "Slot " << i << ": " << entry->value->toString() << endl;
            entry = entry->next;
            empty = false;
        }
    }
    if(empty) cout << "No tasks found." << endl;
}