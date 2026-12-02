#pragma once

#include "Document.h"

class EBook : public Document {
public:
    EBook(const std::string &, const std::string &, int, int, const std::string &, int, int);
    std::string getAuthor() const override {
        return author;
    }
    int getMaxConcurrentReaders() const noexcept override {
        return maxReaders;
    }
    bool isDigital() const noexcept override {
        return true;
    }
    int getLoanDays() const override {
        return loanDays;
    }
    std::string getKind() const override {
        return "EBOOK";
    }
    void save(std::ostream &) const override;
    void print(std::ostream &) const override;

private:
    std::string author;
    int maxReaders, loanDays;
};
