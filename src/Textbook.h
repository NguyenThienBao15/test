#pragma once

#include "Book.h"

class Textbook : public Book {
public:
    Textbook(const std::string &, const std::string &, int, int, const std::string &, const std::string &, const std::string &);
    const std::string &getCourseCode() const noexcept {
        return course;
    }
    int getLoanDays() const override {
        return 30;
    }
    std::string getKind() const override {
        return "TEXTBOOK";
    }
    void save(std::ostream &) const override;
    void print(std::ostream &) const override;

private:
    std::string course;
};
