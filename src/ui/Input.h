// SHARED FILE - safe console input helpers (never leave cin in a failed state).
#pragma once
#include <string>
#include "../common/Date.h"

namespace Input {
    int readInt(const std::string& prompt, int min, int max);
    std::string readLine(const std::string& prompt, bool allowEmpty = false);
    Date readDate(const std::string& prompt, bool allowEmpty = true); // DD/MM/YYYY, empty = no deadline
    bool confirm(const std::string& prompt);                          // y/n
    void pause();
}
