// SHARED FILE
#include "App.h"
#include "Input.h"
#include <iostream>

App::App() : files("data") {}

void App::run() {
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
    if (undo.undo(store, tree, graph)) std::cout << "Last action undone.\n";
    else std::cout << "Nothing to undo.\n";
}

void App::save() {
    if (files.save(store, graph)) std::cout << "Saved.\n";
    else std::cout << "Save failed (or not implemented yet).\n";
}
