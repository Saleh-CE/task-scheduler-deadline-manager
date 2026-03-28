#include <iostream>
#include <string>
#include <limits>
#include "Scheduler.h"
#include "Utils.h"

using namespace std;

void displayMenu() {
    cout << "\n==========================================" << endl;
    cout << "   TASK SCHEDULER & DEADLINE MANAGER" << endl;
    cout << "==========================================" << endl;
    cout << " 1. Add New Task" << endl;
    cout << " 2. Show Next Urgent Task " << endl;
    cout << " 3. Complete Task by ID " << endl; 
    cout << " 4. Undo Last Completion " << endl; 
    cout << " 5. Search Task by ID " << endl;
    cout << " 6. Edit Task " << endl; 
    cout << " 7. Delete Task by ID " << endl;          
    cout << " 8. List All Tasks" << endl;            
    cout << " 9. Save & Exit" << endl;               
    cout << "==========================================" << endl;
    cout << " Enter choice: ";
}

int main() {
    Scheduler myScheduler;
    myScheduler.loadFromFile("tasks_data.txt");
    bool running = true;
    while (running) {
        displayMenu();
        int choice;
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        string id, desc, date;
        int prio;
        Task* existingTask = nullptr; 

        switch (choice) {
            case 1: {
                cout << "Enter Task ID (e.g., t1): ";
                getline(cin, id);
                cout << "Enter Priority (1-100%): ";
                cin >> prio;
                cin.ignore(); 
                cout << "Enter Deadline (YYYY-MM-DD): ";
                getline(cin, date);
                cout << "Enter Description: ";
                getline(cin, desc);
                myScheduler.addTask(id, desc, prio, date);
                Utils::pause();
                break;
            }
            case 2:
                myScheduler.getNextTask();
                Utils::pause();
                break;
            case 3: {
                cout << "Enter Task ID to mark as COMPLETE: ";
                getline(cin, id);
                if (myScheduler.completeTaskByID(id)) {
                    
                } else {
                    cout << "[ERROR] Task ID not found or already completed." << endl;
                }
                Utils::pause();
                break;
            }
            case 4:
                myScheduler.undoLastCompletion();
                Utils::pause();
                break;
            case 5: {
                cout << "Enter Task ID to search: ";
                getline(cin, id);
                myScheduler.findTask(id);
                Utils::pause();
                break;
            }
            
            case 6: { 
                cout << "Enter Task ID to edit: ";
                getline(cin, id);
                
                existingTask = myScheduler.getTask(id);
                if (existingTask == nullptr) {
                    cout << "[ERROR] Task ID not found." << endl;
                    Utils::pause();
                    break;
                }

                cout << "Task found: '" << existingTask->getDescription() << "'. Proceeding with update." << endl;
                cout << "Enter NEW Priority (1-100%) [" << existingTask->getPriority() << "]: ";
                cin >> prio;
                cin.ignore();
                cout << "Enter NEW Description [" << existingTask->getDescription() << "]: ";
                getline(cin, desc);
                
                if (myScheduler.editTask(id, prio, desc)) {
                    cout << "[SUCCESS] Task '" << id << "' updated. Heap reorganized." << endl;
                }
                Utils::pause();
                break;
            }

            case 7: { 
                cout << "Enter Task ID to delete: ";
                getline(cin, id);

                existingTask = myScheduler.getTask(id);
                if (existingTask == nullptr) {
                    cout << "[ERROR] Task ID not found." << endl;
                    Utils::pause();
                    break;
                }
                
                cout << "WARNING: Deleting task '" << existingTask->getDescription() << "'. Continue (y/n)? ";
                string confirm;
                getline(cin, confirm);

                if (confirm == "y" || confirm == "Y") {
                    if (myScheduler.deleteTask(id)) {
                        cout << "[SUCCESS] Task '" << id << "' permanently deleted." << endl;
                    }
                } else {
                    cout << "Deletion cancelled." << endl;
                }
                Utils::pause();
                break;
            }

            case 8:
                myScheduler.listAllTasks();
                Utils::pause();
                break;
            case 9:
                cout << "Saving data..." << endl;
                myScheduler.saveToFile("tasks_data.txt");
                running = false;
                cout << "Goodbye!" << endl;
                break;
            default:
                cout << "Unknown option." << endl;
                break;
        }
    }
    return 0;
}