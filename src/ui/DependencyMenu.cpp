// OWNER: Member B
#include "App.h"
#include "Input.h"
#include <iostream>

void App::dependencyMenu() {
    while (true) {
        std::cout << "\n--- Dependencies ---\n"
                  << "1. Add dependency\n"
                  << "2. Remove dependency\n"
                  << "3. Show all dependencies\n"
                  << "4. Tasks ready to start\n"
                  << "5. All tasks affected by a task (direct + indirect)\n"
                  << "6. Check for circular dependencies\n"
                  << "7. Valid execution order (topological sort)\n"
                  << "0. Back\n";
        switch (Input::readInt("Choice: ", 0, 7)) {
            case 1: addDependencyFlow(); break;
            case 2: removeDependencyFlow(); break;
            case 3: graph.display(store); break;
            case 4: /* TODO(B): print graph.readyTasks(store) */ break;
            case 5: /* TODO(B): ask id, print graph.allDependents(id) */ break;
            case 6: /* TODO(B): graph.hasCycle() */ break;
            case 7: /* TODO(B): graph.topologicalOrder(...) */ break;
            case 0: return;
        }
    }
}

void App::addDependencyFlow() {
    // TODO(B): read ids, check store.exists, graph.addDependency,
    //          on success undo.record(op with type ADD_DEPENDENCY and op.edge)
    std::cout << "(not implemented yet)\n";
}

void App::removeDependencyFlow() { std::cout << "(not implemented yet)\n"; /* TODO(B) */ }
