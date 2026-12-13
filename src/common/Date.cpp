// SHARED FILE - change only with agreement from both members
#include "Date.h"
#include <ctime>
#include <cstdio>

static bool isLeap(int y) { return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0; }

static int daysInMonth(int m, int y) {
    static const int d[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (m == 2 && isLeap(y)) return 29;
    return d[m - 1];
}

bool Date::isValid() const {
    if (year < 1900 || month < 1 || month > 12) return false;
    return day >= 1 && day <= daysInMonth(month, year);
}

std::string Date::toString() const {
    if (!isSet()) return "-";
    char buf[16];
    std::snprintf(buf, sizeof(buf), "%02d/%02d/%04d", day, month, year);
    return buf;
}

bool Date::parse(const std::string& text, Date& out) {
    Date d;
    if (std::sscanf(text.c_str(), "%d/%d/%d", &d.day, &d.month, &d.year) != 3) return false;
    if (!d.isValid()) return false;
    out = d;
    return true;
}

Date Date::today() {
    std::time_t now = std::time(nullptr);
    std::tm* t = std::localtime(&now);
    Date d;
    d.day = t->tm_mday;
    d.month = t->tm_mon + 1;
    d.year = t->tm_year + 1900;
    return d;
}

long Date::toDayNumber() const {
    // Days from 1/1/1900. Good enough for deadline differences.
    long n = 0;
    for (int y = 1900; y < year; y++) n += isLeap(y) ? 366 : 365;
    for (int m = 1; m < month; m++) n += daysInMonth(m, year);
    return n + day;
}

int Date::daysUntil(const Date& other) const {
    return static_cast<int>(other.toDayNumber() - toDayNumber());
}
