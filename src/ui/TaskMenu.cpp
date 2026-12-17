// OWNER: Member A
#include "App.h"
#include "Input.h"
#include <iostream>
// Helper: asks the user for a task id that exists.
// Returns 0 if the user types 0 to cancel.
static int askForTaskId(const TaskStore& store, const std::string& prompt) {
    while (true) {
        int id = Input::readInt(prompt + " (0 to cancel): ", 0, 1000000);
        if (id == 0) {
            return 0;
        }
        if (store.exists(id)) {
            return id;
        }
        std::cout << "  No task with id " << id << ".\n";
    }
}

// Helper: prints every task as one line each.
static void listAllTasks(const TaskStore& store) {
    if (store.count() == 0) {
        std::cout << "No tasks yet.\n";
        return;
    }
    LinkedList<int> ids = store.allIds();
    for (LinkedList<int>::Node* n = ids.begin(); n != nullptr; n = n->next) {
        store.printSummary(n->data);
    }
}

void App::taskMenu() {
    while (true) {
        std::cout << "\n--- Tasks and projects ---\n"
                  << "1. Add task / subtask\n"
                  << "2. Update task\n"
                  << "3. Delete task\n"
                  << "4. Search / view task\n"
                  << "5. Change status\n"
                  << "6. Show project hierarchy\n"
                  << "7. Move task to another project\n"
                  << "0. Back\n";
        switch (Input::readInt("Choice: ", 0, 7)) {
            case 1: addTaskFlow(); break;
            case 2: updateTaskFlow(); break;
            case 3: deleteTaskFlow(); break;
            case 4: searchTaskFlow(); break;
            case 5: markStatusFlow(); break;
            case 6: hierarchyFlow(); break;
            case 7: moveTaskFlow(); break;
            case 0: return;
        }
    }
}

// Feature 1 + 2: add a task with priority, deadline and duration.
void App::addTaskFlow() {
    if (!requireManager()) return;
    std::cout << "\n--- Add task ---\n";
    Task t;
    t.title = Input::readLine("Title: ");
    t.description = Input::readLine("Description (Enter to skip): ", true);
    t.priority = Input::readInt("Priority (1 = highest, 5 = lowest): ", 1, 5);
    t.deadline = Input::readDate("Deadline DD/MM/YYYY (Enter for none): ");
    t.duration = Input::readInt("Estimated duration in days: ", 1, 365);
    t.status = Status::PENDING;

    // Parent task: 0 means this is a new top-level project.
    t.parentId = 0;
    if (store.count() > 0) {
        while (true) {
            int parent = Input::readInt("Parent task id (0 = top-level project): ", 0, 1000000);
            if (parent == 0 || store.exists(parent)) {
                t.parentId = parent;
                break;
            }
            std::cout << "  No task with id " << parent << ".\n";
        }
    }

    int newId = store.addTask(t);

    // tell the other modules about the new task
    tree.addNode(newId, t.parentId);
    graph.addTask(newId);

    // save this action so it can be undone
    Operation op;
    op.type = OpType::ADD_TASK;
    op.after = *store.find(newId);
    undo.record(op);

    std::cout << "Task added with id " << newId << ".\n";
}
// Feature 1 + 2: change a task's details. Pressing Enter keeps the old value.
void App::updateTaskFlow() {
    if (!requireManager()) return;
    std::cout << "\n--- Update task ---\n";
    if (store.count() == 0) {
        std::cout << "No tasks yet.\n";
        return;
    }
    listAllTasks(store);
    int id = askForTaskId(store, "Task id to update");
    if (id == 0) {
        return;
    }

    Task before = *store.find(id);   // keep a copy for undo
    Task after = before;

    std::cout << "Press Enter to keep the current value.\n";

    std::string text = Input::readLine("Title [" + before.title + "]: ", true);
    if (!text.empty()) {
        after.title = text;
    }

    text = Input::readLine("Description [" + before.description + "]: ", true);
    if (!text.empty()) {
        after.description = text;
    }

    // For numbers we read a line first, so Enter can mean "keep".
    text = Input::readLine("Priority 1-5 [" + std::to_string(before.priority) + "]: ", true);
    if (!text.empty()) {
        if (text.size() == 1 && text[0] >= '1' && text[0] <= '5') {
            after.priority = text[0] - '0';
        } else {
            std::cout << "  Not a number from 1 to 5, priority not changed.\n";
        }
    }

    text = Input::readLine("Deadline DD/MM/YYYY [" + before.deadline.toString() + "] (type - to remove): ", true);
    if (text == "-") {
        after.deadline = Date();   // no deadline
    } else if (!text.empty()) {
        Date d;
        if (Date::parse(text, d)) {
            after.deadline = d;
        } else {
            std::cout << "  Wrong date format, deadline not changed.\n";
        }
    }

    text = Input::readLine("Duration in days [" + std::to_string(before.duration) + "]: ", true);
    if (!text.empty()) {
        int days = 0;
        bool ok = true;
        for (int i = 0; i < (int)text.size(); i++) {
            if (text[i] < '0' || text[i] > '9') {
                ok = false;
                break;
            }
            days = days * 10 + (text[i] - '0');
            if (days > 365) {
                ok = false;
                break;
            }
        }
        if (ok && days >= 1) {
            after.duration = days;
        } else {
            std::cout << "  Not a number from 1 to 365, duration not changed.\n";
        }
    }

    store.updateTask(after);

    Operation op;
    op.type = OpType::UPDATE_TASK;
    op.before = before;
    op.after = after;
    undo.record(op);

    std::cout << "Task updated.\n";
}
// Feature 1: delete a task (and all of its dependency links).
void App::deleteTaskFlow() {
    if (!requireManager()) return;
    std::cout << "\n--- Delete task ---\n";
    if (store.count() == 0) {
        std::cout << "No tasks yet.\n";
        return;
    }
    listAllTasks(store);
    int id = askForTaskId(store, "Task id to delete");
    if (id == 0) {
        return;
    }

    // Do not allow deleting a task that still has subtasks.
    // (Simple rule: the user deletes the subtasks first.)
    LinkedList<int> ids = store.allIds();
    for (LinkedList<int>::Node* n = ids.begin(); n != nullptr; n = n->next) {
        const Task* t = store.find(n->data);
        if (t != nullptr && t->parentId == id) {
            std::cout << "Task " << id << " has subtasks. Delete or move them first.\n";
            return;
        }
    }

    store.printTask(id);
    if (!Input::confirm("Delete this task?")) {
        std::cout << "Cancelled.\n";
        return;
    }

    Operation op;
    op.type = OpType::DELETE_TASK;
    op.before = *store.find(id);

    // the graph gives back the edges it removed, so undo can put them back
    op.removedEdges = graph.removeTask(id);
    tree.removeNode(id);
    store.removeTask(id);

    undo.record(op);
    std::cout << "Task deleted.\n";
}
// Feature 1 + 4: search by title, view one task in detail, or list all tasks.
void App::searchTaskFlow() {
    std::cout << "\n--- Search / view ---\n"
              << "1. View task by id\n"
              << "2. Search by title\n"
              << "3. List all tasks\n"
              << "0. Back\n";
    int choice = Input::readInt("Choice: ", 0, 3);

    if (choice == 1) {
        int id = askForTaskId(store, "Task id");
        if (id == 0) {
            return;
        }
        store.printTask(id);

        // show the direct dependency links too (graph is Member B's part)
        LinkedList<int> pre = graph.prerequisitesOf(id);
        LinkedList<int> dep = graph.dependentsOf(id);
        std::cout << "Must wait for  : ";
        if (pre.isEmpty()) std::cout << "-";
        for (LinkedList<int>::Node* n = pre.begin(); n != nullptr; n = n->next) {
            std::cout << n->data << " ";
        }
        std::cout << "\nNeeded by      : ";
        if (dep.isEmpty()) std::cout << "-";
        for (LinkedList<int>::Node* n = dep.begin(); n != nullptr; n = n->next) {
            std::cout << n->data << " ";
        }
        std::cout << "\n";
    } else if (choice == 2) {
        std::string text = Input::readLine("Text to search for: ");
        LinkedList<int> found = store.searchByTitle(text);
        if (found.isEmpty()) {
            std::cout << "No task title contains \"" << text << "\".\n";
        } else {
            std::cout << found.size() << " task(s) found:\n";
            for (LinkedList<int>::Node* n = found.begin(); n != nullptr; n = n->next) {
                store.printSummary(n->data);
            }
        }
    } else if (choice == 3) {
        listAllTasks(store);
    }
}
// Feature 3: change the status of a task (Pending / In progress / Completed).
void App::markStatusFlow() {
    if (role == Role::VIEWER) {
        std::cout << "A Viewer cannot change anything.\n";
        return;
    }
    std::cout << "\n--- Change status ---\n";
    if (store.count() == 0) {
        std::cout << "No tasks yet.\n";
        return;
    }
    listAllTasks(store);
    int id = askForTaskId(store, "Task id");
    if (id == 0) {
        return;
    }

    Task before = *store.find(id);
    std::cout << "Current status: " << statusToString(before.status) << "\n"
              << "1. Pending\n"
              << "2. In progress\n"
              << "3. Completed\n";
    int choice = Input::readInt("New status: ", 1, 3);

    Status newStatus = Status::PENDING;
    if (choice == 2) newStatus = Status::IN_PROGRESS;
    if (choice == 3) newStatus = Status::COMPLETED;

    if (newStatus == before.status) {
        std::cout << "Status is already " << statusToString(newStatus) << ".\n";
        return;
    }

    // Warn if the task is started/finished before its prerequisites are done.
    if (newStatus != Status::PENDING) {
        LinkedList<int> pre = graph.prerequisitesOf(id);
        int notDone = 0;
        for (LinkedList<int>::Node* n = pre.begin(); n != nullptr; n = n->next) {
            const Task* p = store.find(n->data);
            if (p != nullptr && !p->isCompleted()) {
                notDone++;
            }
        }
        if (notDone > 0) {
            std::cout << "Warning: " << notDone << " prerequisite task(s) are not completed yet.\n";
            if (!Input::confirm("Change the status anyway?")) {
                std::cout << "Cancelled.\n";
                return;
            }
        }
    }

    Task after = before;
    after.status = newStatus;
    store.updateTask(after);

    Operation op;
    op.type = OpType::UPDATE_TASK;
    op.before = before;
    op.after = after;
    undo.record(op);

    std::cout << "Status changed to " << statusToString(newStatus) << ".\n";
}
// Feature 11: move a task (and its subtasks) under another parent.
void App::moveTaskFlow() {
    if (!requireManager()) return;
    std::cout << "\n--- Move task to another project ---\n";
    if (store.count() == 0) {
        std::cout << "No tasks yet.\n";
        return;
    }
    listAllTasks(store);
    int id = askForTaskId(store, "Task id to move");
    if (id == 0) {
        return;
    }
    int newParent = Input::readInt("New parent task id (0 = make it a top-level project): ", 0, 1000000);
    if (newParent != 0 && !store.exists(newParent)) {
        std::cout << "No task with id " << newParent << ".\n";
        return;
    }

    Task before = *store.find(id);
    if (before.parentId == newParent) {
        std::cout << "It is already there.\n";
        return;
    }
    if (!tree.moveNode(id, newParent)) {
        std::cout << "A task cannot be moved under itself or one of its own subtasks.\n";
        return;
    }

    Task after = before;
    after.parentId = newParent;
    store.updateTask(after);

    Operation op;
    op.type = OpType::UPDATE_TASK;
    op.before = before;
    op.after = after;
    undo.record(op);

    std::cout << "Task moved.\n";
}
// Feature 12: show the project / subtask tree.
void App::hierarchyFlow() {
    std::cout << "\n--- Project hierarchy ---\n"
              << "1. Show all projects\n"
              << "2. Show one project\n"
              << "0. Back\n";
    int choice = Input::readInt("Choice: ", 0, 2);

    if (choice == 1) {
        tree.display(store);
    } else if (choice == 2) {
        int id = askForTaskId(store, "Project or task id");
        if (id == 0) {
            return;
        }
        tree.displayFrom(id, store);

        LinkedList<int> inside = tree.subtreeOf(id);
        int done = 0;
        for (LinkedList<int>::Node* n = inside.begin(); n != nullptr; n = n->next) {
            const Task* t = store.find(n->data);
            if (t != nullptr && t->isCompleted()) {
                done++;
            }
        }
        std::cout << "Subtasks: " << inside.size() << " (" << done << " completed)\n";
    }
}
