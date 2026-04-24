#include "ImportantTask.h"

ImportantTask::ImportantTask(int id, std::string description, bool completed)
    : Task(id, description, completed) {
}

std::string ImportantTask::getType() const {
    return "Important";
}
