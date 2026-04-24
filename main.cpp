#include <iostream>
#include <string>
#include "TaskManager.h"

int main(int argc, char* argv[]) {
    // We store tasks in the parent directory so the server can easily access it if needed
    // or just in the current execution directory. Let's use tasks.txt.
    TaskManager manager("tasks.txt");

    if (argc < 2) {
        std::cerr << "Usage: task_cli <command> [args...]\n";
        return 1;
    }

    std::string command = argv[1];

    if (command == "list") {
        // Output tasks as JSON
        std::cout << manager.getTasksJSON() << std::endl;
    } else if (command == "add") {
        if (argc < 4) {
            std::cerr << "Usage: task_cli add <isImportant: 0|1> \"<description>\"\n";
            return 1;
        }
        bool isImportant = (std::string(argv[2]) == "1");
        std::string desc = argv[3];
        manager.addTask(desc, isImportant);
        
        // Output updated list
        std::cout << manager.getTasksJSON() << std::endl;
    } else if (command == "complete") {
        if (argc < 3) {
            std::cerr << "Usage: task_cli complete <id>\n";
            return 1;
        }
        int id = std::stoi(argv[2]);
        manager.markTaskCompleted(id);
        
        // Output updated list
        std::cout << manager.getTasksJSON() << std::endl;
    } else {
        std::cerr << "Unknown command: " << command << "\n";
        return 1;
    }

    return 0;
}
