#ifndef TASKMANAGER_H
#define TASKMANAGER_H

#include "Task.h"
#include <vector>
#include <string>

// Manages a list of tasks and file I/O
class TaskManager {
private:
    std::vector<Task*> tasks;
    std::string filename;
    int nextId;

    // Helper to clear memory
    void clearTasks();

public:
    TaskManager(std::string file);
    ~TaskManager();

    void loadFromFile();
    void saveToFile() const;

    void addTask(std::string description, bool isImportant);
    void markTaskCompleted(int id);
    
    // Return a JSON representation of all tasks
    std::string getTasksJSON() const;
};

#endif // TASKMANAGER_H
