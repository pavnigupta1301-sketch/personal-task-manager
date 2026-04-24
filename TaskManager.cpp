#include "TaskManager.h"
#include "ImportantTask.h"
#include <fstream>
#include <iostream>
#include <sstream>

TaskManager::TaskManager(std::string file) : filename(file), nextId(1) {
    loadFromFile();
}

TaskManager::~TaskManager() {
    clearTasks();
}

void TaskManager::clearTasks() {
    for (Task* t : tasks) {
        delete t;
    }
    tasks.clear();
}

void TaskManager::loadFromFile() {
    clearTasks();
    std::ifstream file(filename);
    if (!file.is_open()) return;

    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string idStr, type, compStr, desc;
        
        std::getline(ss, idStr, '|');
        std::getline(ss, type, '|');
        std::getline(ss, compStr, '|');
        std::getline(ss, desc);

        if (idStr.empty()) continue;

        int id = std::stoi(idStr);
        bool completed = (compStr == "1");

        if (type == "Important") {
            tasks.push_back(new ImportantTask(id, desc, completed));
        } else {
            tasks.push_back(new Task(id, desc, completed));
        }

        if (id >= nextId) {
            nextId = id + 1;
        }
    }
    file.close();
}

void TaskManager::saveToFile() const {
    std::ofstream file(filename);
    for (Task* t : tasks) {
        file << t->toFileFormat() << "\n";
    }
    file.close();
}

void TaskManager::addTask(std::string description, bool isImportant) {
    if (isImportant) {
        tasks.push_back(new ImportantTask(nextId++, description));
    } else {
        tasks.push_back(new Task(nextId++, description));
    }
    saveToFile();
}

void TaskManager::markTaskCompleted(int id) {
    for (Task* t : tasks) {
        if (t->getId() == id) {
            t->markCompleted();
            saveToFile();
            return;
        }
    }
}

// Helper function to escape strings for JSON
std::string escapeJSON(const std::string& s) {
    std::string result;
    for (char c : s) {
        if (c == '"') result += "\\\"";
        else if (c == '\\') result += "\\\\";
        else if (c == '\b') result += "\\b";
        else if (c == '\f') result += "\\f";
        else if (c == '\n') result += "\\n";
        else if (c == '\r') result += "\\r";
        else if (c == '\t') result += "\\t";
        else result += c;
    }
    return result;
}

std::string TaskManager::getTasksJSON() const {
    std::string json = "[";
    for (size_t i = 0; i < tasks.size(); ++i) {
        json += "{";
        json += "\"id\":" + std::to_string(tasks[i]->getId()) + ",";
        json += "\"type\":\"" + tasks[i]->getType() + "\",";
        json += "\"completed\":" + std::string(tasks[i]->isCompleted() ? "true" : "false") + ",";
        json += "\"description\":\"" + escapeJSON(tasks[i]->getDescription()) + "\"";
        json += "}";
        if (i < tasks.size() - 1) {
            json += ",";
        }
    }
    json += "]";
    return json;
}
