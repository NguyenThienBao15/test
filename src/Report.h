#pragma once

#include "Date.h"

#include <array>
#include <cstddef>
#include <iosfwd>
#include <vector>

class Branch;
class Document;
class Library;
class Loan;
class Reader;

struct BorrowCount {
    const Document *doc;
    int count;
};
struct OverdueRow {
    const Loan *loan;
    int daysLate;
    long fine;
};
struct ReaderLoanCount {
    const Reader *reader;
    int active;
};
struct EBookStat {
    const Document *doc;
    int capacity;
    int totalLoans;
    int active;
    int expired;
};
struct BranchStat {
    const Branch *branch;
    int titles;
    int copies;
    int borrowedHere;
    int returnedHere;
};

class Report {
public:
    explicit Report(Library &lib);
    std::vector<BorrowCount> topBorrowed(std::size_t limit) const;
    std::vector<OverdueRow> overdueList(const Date &today);
    std::array<long, 12> finesByMonth(int year) const;
    std::vector<ReaderLoanCount> activeLoansPerReader() const;
    std::vector<EBookStat> ebookStats() const;
    std::vector<BranchStat> branchStats() const;
    int crossBranchReturns() const;
    void printTopBorrowed(std::ostream &out, std::size_t limit) const;
    void printOverdue(std::ostream &out, const Date &today);
    void printFinesByMonth(std::ostream &out, int year) const;
    void printActiveLoansPerReader(std::ostream &out) const;
    void printEBookStats(std::ostream &out) const;
    void printBranchStats(std::ostream &out) const;
    void printInventory(std::ostream &out) const;

private:
    Library &lib;
};
