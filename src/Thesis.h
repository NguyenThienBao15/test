#pragma once

#include "Document.h"

class Thesis : public Document {
public:
    Thesis(const std::string &, const std::string &, int, int, const std::string &, const std::string &);
    std::string getAuthor() const override {
        return author;
    }
    int getLoanDays() const override {
        return 0;
    }
    std::string getKind() const override {
        return "THESIS";
    }
    void save(std::ostream &) const override;
    void print(std::ostream &) const override;

private:
    std::string author, supervisor;
};
