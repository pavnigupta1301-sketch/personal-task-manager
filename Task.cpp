#include "Task.h"

// Constructor implementation
Task::Task(int id, std::string description, bool completed) 
    : id(id), description(description), completed(completed) {
}

Task::~Task() {}

int Task::getId() const {
    return id;
}

std::string Task::getDescription() const {
    return description;
}

bool Task::isCompleted() const {
    return completed;
}

void Task::markCompleted() {
    completed = true;
}

std::string Task::getType() const {
    return "Normal";
}

std::string Task::toFileFormat() const {
    // Format: id|type|completed|description
    return std::to_string(id) + "|" + getType() + "|" + 
           (completed ? "1" : "0") + "|" + description;
}
