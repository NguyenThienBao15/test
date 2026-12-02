#pragma once

#include "Reader.h"

class Student : public Reader {
public:
    Student(const std::string &, const std::string &, const Date &, const std::string &, const FinePolicy *);
    const std::string &getFaculty() const noexcept {
        return faculty;
    }
    int getMaxItems() const override {
        return 5;
    }
    std::string getKind() const override {
        return "STUDENT";
    }
    void save(std::ostream &) const override;
    void print(std::ostream &) const override;

private:
    std::string faculty;
};
