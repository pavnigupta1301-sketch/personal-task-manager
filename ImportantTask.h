#ifndef IMPORTANTTASK_H
#define IMPORTANTTASK_H

#include "Task.h"

// Derived class representing an Important Task
class ImportantTask : public Task {
public:
    // Constructor calling base class constructor
    ImportantTask(int id, std::string description, bool completed = false);
    
    // Override base class methods
    std::string getType() const override;
};

#endif // IMPORTANTTASK_H
