#include "Date.h"

Date::Date(const int year, const int month){
    this->year = year;
    this->month = month;
}

Date::Date(const std::string& string){
    this->year = stoi(string.substr(0,4));
    this->month = stoi(string.substr(5,2));
}

bool Date::operator <(const Date& rhs) const{
    if(this->year < rhs.year){
        return true;
    }
    if(this->year > rhs.year){
        return false;
    }
    return this->month < rhs.month;
}

bool Date::operator <=(const Date& rhs) const{
    if(this->year < rhs.year){
        return true;
    }
    if(this->year > rhs.year){
        return false;
    }
    return this->month <= rhs.month;
}

bool Date::operator ==(const Date& rhs) const{
    return this->year == rhs.year && this->month == rhs.month;
}

Date& Date::operator++(){
    if(month < 12){
        ++month;
        return *this;
    }
    month = 1;
    ++year;
    return *this;
}

Date& Date::operator--(){
    if(month > 1){
        --month;
        return *this;
    }
    month = 12;
    --year;
    return *this;
}

Date Date::operator+(const int& rhs) const{
    Date returnDate(*this);
    returnDate.month += rhs;
    while(returnDate.month > 12){
        returnDate.month -= 12;
        returnDate.year++;
    }
    return returnDate;
}

Date Date::operator-(const int& rhs) const{
    Date returnDate(*this);
    returnDate.month -= rhs;
    while(month < 1){
        returnDate.month += 12;
        returnDate.year--;
    }
    return returnDate;
}

std::string Date::toString() const{
    std::string date;
    date.append(std::to_string(year));
    date.append("-");
    if(month < 10){
        date.append("0");
    }
    date.append(std::to_string(month));
    date.append("-01");
    return date;
}