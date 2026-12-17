// SHARED FILE
#include "App.h"
#include "Input.h"
#include <iostream>

App::App() : files("data") {}

void App::run() {
    chooseRole();
    if (files.load(store, tree, graph)) std::cout << "Loaded saved data.\n";

    while (true) {
        std::cout << "\n===== TASK DEPENDENCY MANAGER =====\n"
                  << "1. Tasks and projects\n"
                  << "2. Dependencies\n"
                  << "3. Scheduling and reports\n"
                  << "4. Undo last action\n"
                  << "5. Save\n"
                  << "0. Save and exit\n";
        int choice = Input::readInt("Choice: ", 0, 5);
        switch (choice) {
            case 1: taskMenu(); break;
            case 2: dependencyMenu(); break;
            case 3: scheduleMenu(); break;
            case 4: undoLast(); break;
            case 5: save(); break;
            case 0: save(); return;
        }
    }
}

void App::undoLast() {
    if (!requireManager()) return;
    if (undo.undo(store, tree, graph)) std::cout << "Last action undone.\n";
    else std::cout << "Nothing to undo.\n";
}

void App::save() {
    if (files.save(store, graph)) std::cout << "Saved.\n";
    else std::cout << "Save failed (or not implemented yet).\n";
}
// Asks who is using the program. Called once at start-up.
void App::chooseRole() {
    std::cout << "\nWho is using the program?\n"
              << "1. Project Manager (can do everything)\n"
              << "2. Team Member (can view everything and change task status)\n"
              << "3. Viewer (can only view)\n";
    int choice = Input::readInt("Choice: ", 1, 3);
    if (choice == 1) role = Role::PROJECT_MANAGER;
    if (choice == 2) role = Role::TEAM_MEMBER;
    if (choice == 3) role = Role::VIEWER;
}
// Returns true for the Project Manager. Otherwise prints why and returns false.
bool App::requireManager() const {
    if (role == Role::PROJECT_MANAGER) {
        return true;
    }
    std::cout << "Only the Project Manager can do this.\n";
    return false;
}
