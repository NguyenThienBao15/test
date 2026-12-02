#pragma once

#include "Document.h"

class Magazine : public Document {
public:
    Magazine(const std::string &, const std::string &, int, int, int, int);
    int getIssue() const noexcept {
        return issue;
    }
    int getMonth() const noexcept {
        return month;
    }
    int getLoanDays() const override {
        return 7;
    }
    std::string getKind() const override {
        return "MAGAZINE";
    }
    void save(std::ostream &) const override;
    void print(std::ostream &) const override;

private:
    int issue, month;
};
