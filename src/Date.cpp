#include "Date.h"

#include <array>
#include <iomanip>
#include <istream>
#include <ostream>
#include <sstream>
#include <stdexcept>

namespace {
    bool leap(int year) {
        return year % 400 == 0 || (year % 4 == 0 && year % 100 != 0);
    }
    int monthDays(int month, int year) {
        static const int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        return daysInMonth[month - 1] + (month == 2 && leap(year) ? 1 : 0);
    }
} 
bool Date::isValid(int day, int month, int year) noexcept {
    return year >= 1 && month >= 1 && month <= 12 && day >= 1 && day <= monthDays(month, year);
}
Date::Date(int day, int month, int year) : day(day), month(month), year(year) {
    if (!isValid(day, month, year)) {
        throw std::invalid_argument("Ngay khong hop le");
    }
}
long long Date::serial() const noexcept {
    long long serialDay = 0;
    for (int yearIndex = 1; yearIndex < year; ++yearIndex) {
        serialDay += leap(yearIndex) ? 366 : 365;
    }
    for (int monthIndex = 1; monthIndex < month; ++monthIndex) {
        serialDay += monthDays(monthIndex, year);
    }
    return serialDay + day;
}
bool Date::operator<(const Date &otherDate) const noexcept {
    return serial() < otherDate.serial();
}
bool Date::operator==(const Date &otherDate) const noexcept {
    return day == otherDate.day && month == otherDate.month && year == otherDate.year;
}
int Date::operator-(const Date &otherDate) const {
    auto dayDifference = serial() - otherDate.serial();
    if (dayDifference > 2147483647LL || dayDifference < (-2147483647LL - 1)) {
        throw std::overflow_error("Khoang cach ngay qua lon");
    }
    return static_cast<int>(dayDifference);
}
Date Date::fromSerial(long long serialDay) {
    if (serialDay < 1) {
        throw std::out_of_range("Ngay nam ngoai mien ho tro");
    }
    int year = 1;
    while (serialDay > (leap(year) ? 366 : 365)) {
        serialDay -= leap(year) ? 366 : 365;
        ++year;
    }
    int month = 1;
    while (serialDay > monthDays(month, year)) {
        serialDay -= monthDays(month, year);
        ++month;
    }
    return Date(static_cast<int>(serialDay), month, year);
}
Date Date::operator+(int daysToAdd) const {
    if (daysToAdd < 0) {
        throw std::invalid_argument("So ngay cong phai khong am");
    }
    return fromSerial(serial() + daysToAdd);
}
std::ostream &operator<<(std::ostream &out, const Date &date) {
    char previousFill = out.fill('0');
    out << std::setw(2) << date.getDay() << '/' << std::setw(2) << date.getMonth() << '/' << std::setw(4) << date.getYear();
    out.fill(previousFill);
    return out;
}
std::istream &operator>>(std::istream &input, Date &date) {
    std::string dateText;
    if (!(input >> dateText)) {
        return input;
    }
    int dayValue, monthValue, yearValue;
    char firstSeparator, secondSeparator;
    std::istringstream fields(dateText);
    if (!(fields >> dayValue >> firstSeparator >> monthValue >> secondSeparator >> yearValue) || firstSeparator != '/' || secondSeparator != '/' || fields.peek() != std::char_traits<char>::eof() || !Date::isValid(dayValue, monthValue, yearValue)) {
        input.setstate(std::ios::failbit);
        return input;
    }
    date = Date(dayValue, monthValue, yearValue);
    return input;
}
