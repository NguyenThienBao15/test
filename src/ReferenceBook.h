#pragma once

#include "Book.h"

class ReferenceBook : public Book {
public:
    using Book::Book;
    int getLoanDays() const override {
        return 0;
    }
    std::string getKind() const override {
        return "REFERENCE";
    }
    void save(std::ostream &out) const override;
    void print(std::ostream &out) const override;
};
