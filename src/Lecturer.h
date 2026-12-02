#pragma once

#include "Reader.h"

class Lecturer : public Reader {
public:
    Lecturer(const std::string &, const std::string &, const Date &, const std::string &, const FinePolicy *);
    const std::string &getDepartment() const noexcept {
        return department;
    }
    int getMaxItems() const override {
        return 10;
    }
    int getLoanFactor() const override {
        return 2;
    }
    std::string getKind() const override {
        return "LECTURER";
    }
    void save(std::ostream &) const override;
    void print(std::ostream &) const override;

private:
    std::string department;
};
