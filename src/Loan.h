#pragma once

#include "Date.h"

#include <iosfwd>
#include <string>

class Reader;
class Document;
class Loan {
public:
    Loan(const std::string &, Reader *, Document *, const Date &, const Date &, const std::string &borrowedBranch = "", const Date &returned = Date(1, 1, 2000), bool returnedFlag = false, const std::string &returnedBranch = "", bool expired = false);
    const std::string &getId() const noexcept {
        return id;
    }
    Reader *getReader() const noexcept {
        return reader;
    }
    Document *getDocument() const noexcept {
        return document;
    }
    const Date &getBorrowed() const noexcept {
        return borrowed;
    }
    const Date &getDue() const noexcept {
        return due;
    }
    const Date &getReturned() const noexcept {
        return returned;
    }
    bool isReturned() const noexcept {
        return returnedFlag;
    }
    bool isExpired() const noexcept {
        return expired;
    }
    const std::string &getBorrowedBranch() const noexcept {
        return borrowedBranch;
    }
    const std::string &getReturnedBranch() const noexcept {
        return returnedBranch;
    }
    void close(const Date &, const std::string &returnBranch = "");
    void expire();
    int daysLate(const Date &) const;
    bool isOverdue(const Date &) const;

private:
    std::string id;
    Reader *reader;
    Document *document;
    Date borrowed, due, returned;
    std::string borrowedBranch, returnedBranch;
    bool returnedFlag, expired;
};
std::ostream &operator<<(std::ostream &, const Loan &);
