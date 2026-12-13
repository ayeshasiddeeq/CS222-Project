// SHARED FILE - change only with agreement from both members (see docs/WORKFLOW.md)
#pragma once
#include <string>

// Simple calendar date used for task deadlines.
struct Date {
    int day = 0;
    int month = 0;
    int year = 0;

    bool isSet() const { return year != 0; }
    bool isValid() const;
    std::string toString() const;               // "DD/MM/YYYY", or "-" if not set
    static bool parse(const std::string& text, Date& out); // reads "DD/MM/YYYY"
    static Date today();

    long toDayNumber() const;                   // days since a fixed epoch, for differences
    int daysUntil(const Date& other) const;     // other - this, in days

    bool operator<(const Date& o) const  { return toDayNumber() < o.toDayNumber(); }
    bool operator==(const Date& o) const { return day == o.day && month == o.month && year == o.year; }
};
