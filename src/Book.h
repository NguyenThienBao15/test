#pragma once

#include "Document.h"

class Book : public Document {
public:
    Book(const std::string &, const std::string &, int, int, const std::string &, const std::string &);
    std::string getAuthor() const override {
        return author;
    }
    const std::string &getPublisher() const noexcept {
        return publisher;
    }
    int getLoanDays() const override {
        return 14;
    }
    std::string getKind() const override {
        return "BOOK";
    }
    void save(std::ostream &) const override;
    void print(std::ostream &) const override;

protected:
    std::string author, publisher;
};
