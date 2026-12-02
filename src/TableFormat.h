#pragma once

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <ios>
#include <iostream>
#include <ostream>
#include <sstream>
#include <string>
#include <vector>

namespace tbl {
    inline bool &colorEnabledFlag() {
        static bool enabled = true;
        return enabled;
    }
    inline void setColorEnabled(bool enabled) {
        colorEnabledFlag() = enabled;
    }
    inline bool colorEnabled(const std::ostream &out) {
        return colorEnabledFlag() && &out == static_cast<const std::ostream *>(&std::cout);
    }
    class FlagGuard {
    public:
        explicit FlagGuard(std::ostream &out): out(out), flags(out.flags()), precision(out.precision()), fill(out.fill()) {

        }
        ~FlagGuard() {
            out.flags(flags);
            out.precision(precision);
            out.fill(fill);
        }
        FlagGuard(const FlagGuard &) = delete;
        FlagGuard &operator=(const FlagGuard &) = delete;

    private:
        std::ostream &out;
        std::ios::fmtflags flags;
        std::streamsize precision;
        char fill;
    };
    inline std::string fit(const std::string &value, std::size_t width) {
        if (value.size() <= width) {
            return value;
        }
        if (width <= 3) {
            return value.substr(0, width);
        }
        return value.substr(0, width - 3) + "...";
    }
    inline std::string trim(const std::string &value) {
        std::size_t first = 0;
        while (first < value.size() && std::isspace(static_cast<unsigned char>(value[first]))) {
            ++first;
        }
        std::size_t last = value.size();
        while (last > first && std::isspace(static_cast<unsigned char>(value[last - 1]))) {
            --last;
        }
        return value.substr(first, last - first);
    }
    inline std::string center(const std::string &value, std::size_t width) {
        const std::string clipped = fit(value, width);
        const std::size_t left = (width > clipped.size()) ? (width - clipped.size()) / 2 : 0;
        const std::size_t right = (width > clipped.size()) ? width - clipped.size() - left : 0;
        return std::string(left, ' ') + clipped + std::string(right, ' ');
    }
    inline void printBoxBorder(std::ostream &out, std::size_t width) {
        out << '+' << std::string(width, '-') << "+\n";
    }
    inline void printBoxRow(std::ostream &out, const std::string &value, std::size_t width, bool centered = false) {
        const std::string cell = centered ? center(value, width) : fit(value, width);
        out << '|' << cell << std::string(width - cell.size(), ' ') << "|\n";
    }
    inline void printMenuRow(std::ostream &out, const std::string &value, std::size_t width) {
        const std::string cell = fit(value, width);
        std::size_t choiceEnd = 0;
        while (choiceEnd < cell.size() && std::isdigit(static_cast<unsigned char>(cell[choiceEnd]))) {
            ++choiceEnd;
        }
        if (choiceEnd == 0 || choiceEnd + 1 >= cell.size() || cell[choiceEnd] != '.' || cell[choiceEnd + 1] != ' ') {
            printBoxRow(out, value, width);
            return;
        }
        ++choiceEnd;
        out << '|';
        if (colorEnabled(out)) {
            out << "\033[1;36m";
        }
        out << cell.substr(0, choiceEnd);
        if (colorEnabled(out)) {
            out << "\033[0m";
        }
        out << cell.substr(choiceEnd) << std::string(width - cell.size(), ' ') << "|\n";
    }
    inline void printMenu(std::ostream &out, const std::string &title, const std::vector<std::string> &rows, std::size_t width = 56) {
        if (width < 20) {
            width = 20;
        }
        printBoxBorder(out, width);
        printBoxRow(out, title, width, true);
        printBoxBorder(out, width);
        for (const std::string &row : rows) {
            printMenuRow(out, row, width);
        }
        printBoxBorder(out, width);
    }
    inline std::string money(long value) {
        const bool negative = value < 0;
        unsigned long magnitude = negative ? static_cast<unsigned long>(-(value + 1)) + 1UL : static_cast<unsigned long>(value);
        std::string digits = std::to_string(magnitude);
        for (std::ptrdiff_t i = static_cast<std::ptrdiff_t>(digits.size()) - 3; i > 0; i -= 3) {
            digits.insert(static_cast<std::size_t>(i), ".");
        }
        return negative ? "-" + digits : digits;
    }
    inline std::string rule(std::size_t width) {
        return std::string(width, '-');
    }
    template <class T> inline std::string str(const T &value) {
        std::ostringstream stream;
        stream << value;
        return stream.str();
    }
    inline std::string lower(std::string value) {
        std::transform(value.begin(), value.end(), value.begin(), [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
        return value;
    }
} 
