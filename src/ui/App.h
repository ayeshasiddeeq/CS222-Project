// SHARED FILE - owns every module and runs the main menu.
// Menu handlers are split into separate .cpp files by owner, so the two members
// never edit the same file:
//   TaskMenu.cpp        -> Member A
//   DependencyMenu.cpp  -> Member B
//   ScheduleMenu.cpp    -> Member B
#pragma once
#include "../core/TaskStore.h"
#include "../core/ProjectTree.h"
#include "../core/UndoManager.h"
#include "../core/FileManager.h"
#include "../graph/DependencyGraph.h"

// The three kinds of user. Roles only limit what someone can do (no passwords).
enum class Role { PROJECT_MANAGER, TEAM_MEMBER, VIEWER };
class App {
public:
    App();
    void run();

private:
    TaskStore store;
    ProjectTree tree;
    DependencyGraph graph;
    UndoManager undo;
    FileManager files;
    Role role = Role::PROJECT_MANAGER;

    // Member A - TaskMenu.cpp
    void taskMenu();            // Features 1-4, 11-12
    void addTaskFlow();
    void updateTaskFlow();
    void deleteTaskFlow();      // must also graph.removeTask + record removedEdges for undo
    void searchTaskFlow();
    void markStatusFlow();
    void hierarchyFlow();
    void moveTaskFlow();        // Feature 11: change a task's parent

    // Member B - DependencyMenu.cpp
    void dependencyMenu();      // Features 5-10
    void addDependencyFlow();   // must call undo.record(ADD_DEPENDENCY)
    void removeDependencyFlow();// must call undo.record(REMOVE_DEPENDENCY)

    // Member B - ScheduleMenu.cpp
    void scheduleMenu();        // Features 13-19

    // Shared - App.cpp
    void undoLast();
    void save();
    void chooseRole();
    bool requireManager() const;   // false (with a message) if not the Project Manager
};