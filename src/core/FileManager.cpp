#include "FileManager.h"
#include "TaskStore.h"
#include "ProjectTree.h"
#include "../graph/DependencyGraph.h"
#include <fstream>
#include <iostream>

FileManager::FileManager(const std::string& dataDir) : dir(dataDir) {}

// Writes every task and every dependency to the two files. O(n + e)
bool FileManager::save(const TaskStore& store, const DependencyGraph& graph) const {
    std::ofstream taskFile(dir + "/tasks.txt");
    if (!taskFile) {
        return false;   // e.g. the data folder does not exist
    }
    taskFile << "NEXT_ID|" << store.peekNextId() << "\n";

    LinkedList<int> ids = store.allIds();
    for (LinkedList<int>::Node* n = ids.begin(); n != nullptr; n = n->next) {
        const Task* t = store.find(n->data);
        if (t == nullptr) {
            continue;
        }
        taskFile << t->id << "|" << t->title << "|" << t->description << "|"
                 << t->priority << "|" << t->deadline.toString() << "|"
                 << t->duration << "|" << (int)t->status << "|" << t->parentId << "\n";
    }
    taskFile.close();

    std::ofstream depFile(dir + "/dependencies.txt");
    if (!depFile) {
        return false;
    }
    LinkedList<Edge> edges = graph.getAllEdges();
    for (LinkedList<Edge>::Node* n = edges.begin(); n != nullptr; n = n->next) {
        depFile << n->data.from << "|" << n->data.to << "\n";
    }
    return true;
}

// Helper: splits "a|b|c" into parts[0], parts[1], ... Returns how many parts there are.
static int splitLine(const std::string& line, std::string parts[], int maxParts) {
    int count = 0;
    std::string current = "";
    for (int i = 0; i < (int)line.size(); i++) {
        if (line[i] == '|') {
            if (count < maxParts) {
                parts[count] = current;
            }
            count++;
            current = "";
        } else if (line[i] != '\r') {   // ignore Windows line endings
            current += line[i];
        }
    }
    if (count < maxParts) {
        parts[count] = current;
    }
    count++;
    return count;
}

// Helper: text to int. Returns false if the text is not a whole number.
static bool toInt(const std::string& text, int& out) {
    try {
        size_t used = 0;
        int value = std::stoi(text, &used);
        if (used != text.size()) {
            return false;
        }
        out = value;
        return true;
    } catch (...) {
        return false;
    }
}

// Reads both files and rebuilds the store, tree and graph. O(n + e)
bool FileManager::load(TaskStore& store, ProjectTree& tree, DependencyGraph& graph) const {
    std::ifstream taskFile(dir + "/tasks.txt");
    if (!taskFile) {
        return false;   // no saved data yet (first run), not an error
    }

    store.clear();
    graph.clear();
    int nextId = 1;
    std::string line;

    while (std::getline(taskFile, line)) {
        if (line.empty() || line == "\r") {
            continue;
        }
        std::string parts[8];
        int n = splitLine(line, parts, 8);

        if (n == 2 && parts[0] == "NEXT_ID") {
            toInt(parts[1], nextId);
            continue;
        }

        Task t;
        int status = 0;
        if (n != 8 || !toInt(parts[0], t.id) || !toInt(parts[3], t.priority)
            || !toInt(parts[5], t.duration) || !toInt(parts[6], status)
            || !toInt(parts[7], t.parentId)) {
            std::cout << "Skipped a bad line in tasks.txt: " << line << "\n";
            continue;
        }
        t.title = parts[1];
        t.description = parts[2];
        Date::parse(parts[4], t.deadline);   // "-" means no deadline, so parse just fails
        if (status < 0 || status > 2) {
            status = 0;
        }
        t.status = (Status)status;

        store.restoreTask(t);
        graph.addTask(t.id);
    }
    if (nextId > store.peekNextId()) {
        store.setNextId(nextId);
    }
    tree.rebuild(store);

    std::ifstream depFile(dir + "/dependencies.txt");
    while (depFile && std::getline(depFile, line)) {
        std::string parts[2];
        int from = 0;
        int to = 0;
        if (splitLine(line, parts, 2) != 2 || !toInt(parts[0], from) || !toInt(parts[1], to)) {
            continue;
        }
        if (!graph.addDependency(from, to)) {
            std::cout << "Skipped dependency " << from << " -> " << to
                      << " (missing task, or it would make a cycle).\n";
        }
    }
    return true;
}
