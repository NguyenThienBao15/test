#pragma once

#include "Branch.h"
#include "Date.h"
#include "Document.h"
#include "FinePolicy.h"
#include "Loan.h"
#include "Reader.h"
#include "Repository.h"

#include <map>
#include <memory>
#include <string>
#include <vector>
class Library {
public:
    Library() = default;
    Library(const Library &) = delete;
    Library &operator=(const Library &) = delete;
    Repository<Document> &getDocuments() noexcept {
        return documents;
    }
    const Repository<Document> &getDocuments() const noexcept {
        return documents;
    }
    Repository<Reader> &getReaders() noexcept {
        return readers;
    }
    const Repository<Reader> &getReaders() const noexcept {
        return readers;
    }
    std::vector<Loan> &getLoans() noexcept {
        return loans;
    }
    const std::vector<Loan> &getLoans() const noexcept {
        return loans;
    }
    bool addBranch(const std::string &id, const std::string &name);
    bool addDocument(Document *doc, const std::string &initialBranch);
    bool addReader(Reader *reader);
    const Branch *findBranch(const std::string &id) const;
    Branch *findBranch(const std::string &id);
    const std::map<std::string, Branch> &getBranches() const noexcept {
        return branches;
    }
    const Loan *findLoan(const std::string &id) const;
    const Loan &borrow(const std::string &readerId, const std::string &docId, const Date &today, const std::string &branchId = "");
    long giveBack(const std::string &loanId, const Date &returnedDate, const std::string &returnBranch = "");
    std::vector<const Loan *> overdue(const Date &today);
    void expireDigitalLoans(const Date &today);
    void transferCopies(const std::string &docId, const std::string &fromBranch, const std::string &toBranch, int quantity);
    bool removeDocument(const std::string &id);
    bool removeReader(const std::string &id);
    bool load(const std::string &directory);
    bool save(const std::string &directory) const;
    const FinePolicy *getPerDayPolicy() const {
        return &perDay;
    }
    const FinePolicy *getNoFinePolicy() const {
        return &noFine;
    }
    const FinePolicy *getProgressivePolicy() const {
        return &progressive;
    }
    const FinePolicy *getStudentPolicy() const {
        return &perDay;
    }
    const FinePolicy *getLecturerPolicy() const {
        return &noFine;
    }
    const FinePolicy *getGuestPolicy() const {
        return &progressive;
    }

private:
    Repository<Document> documents;
    Repository<Reader> readers;
    std::vector<Loan> loans;
    std::map<std::string, Branch> branches;
    PerDayFine perDay;
    NoFine noFine;
    ProgressiveFine progressive;
    unsigned long nextLoanNumber = 1;
    bool readerHasOverdue(const Reader *, const Date &) const;
    int activeLoans(const Reader *) const;
    bool alreadyHasDocument(const Reader *, const Document *) const;
    int activeDigitalReaders(const Document *) const;
    void refreshAvailable(Document *);
};
