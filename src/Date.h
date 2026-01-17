#pragma once

#include <string>

struct Date{

    int year;
    int month;

    Date(const int year, const int month);
    Date(const std::string& string);
    bool operator <(const Date& rhs) const;
    bool operator <=(const Date& rhs) const;
    bool operator ==(const Date& rhs) const;
    Date& operator++();
    Date& operator--();
    Date operator+(const int& rhs) const;
    Date operator-(const int& rhs) const;
    std::string toString() const;
};