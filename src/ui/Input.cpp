// SHARED FILE
#include "Input.h"
#include <cstdlib>
#include <iostream>
#include <limits>

namespace Input {

std::string readLine(const std::string& prompt, bool allowEmpty) {
    std::string s;
    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, s)) {
            std::cout << "\nInput ended. Exiting.\n";
            std::exit(0);
        }
        for (char& c : s) if (c == '|') c = '/';   // '|' is our file separator
    
        if (!s.empty() || allowEmpty) return s;
        std::cout << "  Input cannot be empty.\n";
    }
}

int readInt(const std::string& prompt, int min, int max) {
    while (true) {
        std::string s = readLine(prompt);
        try {
            size_t used = 0;
            int v = std::stoi(s, &used);
            if (used == s.size() && v >= min && v <= max) return v;
        } catch (...) {}
        std::cout << "  Enter a number from " << min << " to " << max << ".\n";
    }
}

Date readDate(const std::string& prompt, bool allowEmpty) {
    while (true) {
        std::string s = readLine(prompt, allowEmpty);
        if (s.empty() && allowEmpty) return Date();
        Date d;
        if (Date::parse(s, d)) return d;
        std::cout << "  Use the format DD/MM/YYYY.\n";
    }
}

bool confirm(const std::string& prompt) {
    std::string s = readLine(prompt + " (y/n): ");
    return !s.empty() && (s[0] == 'y' || s[0] == 'Y');
}

void pause() {
    std::cout << "\nPress Enter to continue...";
    std::string s;
    std::getline(std::cin, s);
}

}
