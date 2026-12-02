#pragma once

#include <iosfwd>

class Date {
public:
    Date(int day = 1, int month = 1, int year = 2000);
    int getDay() const noexcept {
        return day;
    }
    int getMonth() const noexcept {
        return month;
    }
    int getYear() const noexcept {
        return year;
    }
    bool operator<(const Date &rhs) const noexcept;
    bool operator==(const Date &rhs) const noexcept;
    bool operator<=(const Date &rhs) const noexcept {
        return *this < rhs || *this == rhs;
    }
    int operator-(const Date &rhs) const;
    Date operator+(int days) const;
    static bool isValid(int day, int month, int year) noexcept;

private:
    int day, month, year;
    long long serial() const noexcept;
    static Date fromSerial(long long value);
};
std::ostream &operator<<(std::ostream &out, const Date &date);
std::istream &operator>>(std::istream &in, Date &date);
