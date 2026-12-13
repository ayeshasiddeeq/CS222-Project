// OWNER: Member A
#include "App.h"
#include "Input.h"
#include <iostream>

void App::taskMenu() {
    while (true) {
        std::cout << "\n--- Tasks and projects ---\n"
                  << "1. Add task / subtask\n"
                  << "2. Update task\n"
                  << "3. Delete task\n"
                  << "4. Search / view task\n"
                  << "5. Change status\n"
                  << "6. Show project hierarchy\n"
                  << "0. Back\n";
        switch (Input::readInt("Choice: ", 0, 6)) {
            case 1: addTaskFlow(); break;
            case 2: updateTaskFlow(); break;
            case 3: deleteTaskFlow(); break;
            case 4: searchTaskFlow(); break;
            case 5: markStatusFlow(); break;
            case 6: hierarchyFlow(); break;
            case 0: return;
        }
    }
}

void App::addTaskFlow() {
    // TODO(A): read fields with Input::*, store.addTask, tree.addNode, graph.addTask,
    //          undo.record({OpType::ADD_TASK, ...})
    std::cout << "(not implemented yet)\n";
}
void App::updateTaskFlow()  { std::cout << "(not implemented yet)\n"; /* TODO(A) */ }
void App::deleteTaskFlow()  { std::cout << "(not implemented yet)\n"; /* TODO(A) */ }
void App::searchTaskFlow()  { std::cout << "(not implemented yet)\n"; /* TODO(A) */ }
void App::markStatusFlow()  { std::cout << "(not implemented yet)\n"; /* TODO(A) */ }
void App::hierarchyFlow()   { tree.display(store); }
