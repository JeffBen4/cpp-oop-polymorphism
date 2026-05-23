#include <iostream>
#include <vector>
#include <string>

using namespace std;

// Base class representing a generic Task
class Task {
protected:
    string description;
    bool isCompleted;

public:
    // Constructor to initialize a task with a description
    Task(string desc) : description(desc), isCompleted(false) {}

    // Virtual destructor to ensure proper cleanup of derived classes
    virtual ~Task() {}

    // Pure virtual function that makes this class abstract
    virtual void displayTask() const = 0;

    // Function to mark the task as done
    void markAsCompleted() {
        isCompleted = true;
    }

    // Function to check if the task is completed
    bool getStatus() const {
        return isCompleted;
    }
};

// Derived class representing a regular, everyday task
class RegularTask : public Task {
public:
    // Constructor calling the base class constructor
    RegularTask(string desc) : Task(desc) {}

    // Overridden function to display a regular task
    void displayTask() const override {
        cout << (isCompleted ? "[X] " : "[ ] ") << "Regular Task: " << description << endl;
    }
};

// Derived class representing an urgent task with a specific deadline
class UrgentTask : public Task {
private:
    string deadline;

public:
    // Constructor calling the base class constructor and setting the deadline
    UrgentTask(string desc, string timeLimit) : Task(desc), deadline(timeLimit) {}

    // Overridden function to display an urgent task with its deadline
    void displayTask() const override {
        cout << (isCompleted ? "[X] " : "[!] ") << "URGENT TASK: " << description 
             << " (Due: " << deadline << ")" << endl;
    }
};

// Class to manage the to-do list using a vector of pointers
class TaskManager {
private:
    // STL vector storing base class pointers for polymorphism
    vector<Task*> taskList;

public:
    // Destructor to free the dynamically allocated memory
    ~TaskManager() {
        for (Task* t : taskList) {
            delete t; // Frees memory created by 'new'
        }
    }

    // Function to dynamically create and add a regular task
    void addRegularTask(string desc) {
        taskList.push_back(new RegularTask(desc));
    }

    // Function to dynamically create and add an urgent task
    void addUrgentTask(string desc, string deadline) {
        taskList.push_back(new UrgentTask(desc, deadline));
    }

    // Function to display all tasks in the list
    void showAllTasks() const {
        if (taskList.empty()) {
            cout << "Your to-do list is empty!\n";
            return;
        }
        
        for (size_t i = 0; i < taskList.size(); i++) {
            cout << i + 1 << ". ";
            taskList[i]->displayTask(); // Polymorphic call
        }
    }

    // Function to mark a specific task as completed based on its number
    void completeTask(int index) {
        // Adjust index to match vector (0-based indexing)
        int actualIndex = index - 1; 
        
        if (actualIndex >= 0 && actualIndex < taskList.size()) {
            taskList[actualIndex]->markAsCompleted();
            cout << "Task marked as completed!\n";
        } else {
            cout << "Invalid task number.\n";
        }
    }
};

// Function to display the user menu
void displayMenu() {
    cout << "\n===============================\n";
    cout << "      Simple To-Do List        \n";
    cout << "===============================\n";
    cout << "1. Add a Regular Task\n";
    cout << "2. Add an Urgent Task\n";
    cout << "3. View All Tasks\n";
    cout << "4. Mark a Task as Completed\n";
    cout << "5. Exit\n";
    cout << "Choose an option: ";
}

// Main execution function
int main() {
    TaskManager manager;
    int choice;

    // Infinite loop to keep the menu running
    while (true) {
        displayMenu();
        cin >> choice;

        // Input validation to handle non-integer characters
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Please enter a valid number.\n";
            continue;
        }

        // Switch conditional statement to process user choice
        switch (choice) {
            case 1: {
                string desc;
                cout << "Enter task description: ";
                cin.ignore();
                getline(cin, desc);
                
                manager.addRegularTask(desc);
                cout << "Regular task added.\n";
                break;
            }
            case 2: {
                string desc, deadline;
                cout << "Enter task description: ";
                cin.ignore();
                getline(cin, desc);
                cout << "Enter deadline (e.g., Tomorrow, 5:00 PM): ";
                getline(cin, deadline);
                
                manager.addUrgentTask(desc, deadline);
                cout << "Urgent task added.\n";
                break;
            }
            case 3:
                cout << "\n--- My Tasks ---\n";
                manager.showAllTasks();
                break;
            case 4: {
                int taskNum;
                cout << "\n--- My Tasks ---\n";
                manager.showAllTasks();
                cout << "\nEnter the number of the task you finished: ";
                cin >> taskNum;
                
                manager.completeTask(taskNum);
                break;
            }
            case 5:
                cout << "Exiting program. Have a productive day!\n";
                return 0; // Exits the program
            default:
                cout << "Invalid option. Try again.\n";
        }
    }
    return 0;
}