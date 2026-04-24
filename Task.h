#ifndef TASK_H
#define TASK_H

#include <string>

// Base class representing a Task
class Task {
protected:
    int id;
    std::string description;
    bool completed;

public:
    // Constructor
    Task(int id, std::string description, bool completed = false);
    
    // Virtual destructor
    virtual ~Task();

    // Getters
    int getId() const;
    std::string getDescription() const;
    bool isCompleted() const;

    // Setters
    void markCompleted();

    // Virtual function to get the type of task (Demonstrates polymorphism)
    virtual std::string getType() const;
    
    // Convert to a simple CSV format string for file storage
    virtual std::string toFileFormat() const;
};

#endif // TASK_H
