#include "Library.h"
#include "Factories.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>

namespace {
    std::string trim(const std::string &value) {
        auto firstNonWhitespace = value.find_first_not_of(" \t\r\n");
        if (firstNonWhitespace == std::string::npos) {
            return {};
        }
        auto lastNonWhitespace = value.find_last_not_of(" \t\r\n");
        return value.substr(firstNonWhitespace, lastNonWhitespace - firstNonWhitespace + 1);
    }
    std::vector<std::string> fields(const std::string &line) {
        std::vector<std::string> parsedFields;
        std::string currentField;
        for (char character : line) {
            if (character == ';') {
                parsedFields.push_back(trim(currentField));
                currentField.clear();
            } else {
                currentField += character;
            }
        }
        parsedFields.push_back(trim(currentField));
        return parsedFields;
    }
    std::string path(const std::string &directory, const std::string &fileName) {
        return directory.empty() ? fileName : (directory.back() == '/' || directory.back() == '\\' ? directory + fileName : directory + "/" + fileName);
    }
    bool skip(const std::string &line) {
        auto trimmedLine = trim(line);
        return trimmedLine.empty() || trimmedLine[0] == '#';
    }
}
bool Library::addBranch(const std::string &id, const std::string &name) {
    if (branches.count(id)) {
        return false;
    }
    branches.emplace(id, Branch(id, name));
    return true;
}
Branch *Library::findBranch(const std::string &id) {
    auto branchPosition = branches.find(id);
    return branchPosition == branches.end() ? nullptr : &branchPosition->second;
}
const Branch *Library::findBranch(const std::string &id) const {
    auto branchPosition = branches.find(id);
    return branchPosition == branches.end() ? nullptr : &branchPosition->second;
}
bool Library::addDocument(Document *document, const std::string &branch) {
    if (!document) {
        return false;
    }
    if (documents.find(document->getId())) {
        return false;
    }
    if (document->isDigital()) {
        if (!branch.empty()) {
            return false;
        }
    } else {
        auto targetBranch = findBranch(branch);
        if (!targetBranch) {
            return false;
        }
        targetBranch->setAvailable(document->getId(), document->getTotalCopies());
    }
    if (!documents.add(document)) {
        return false;
    }
    refreshAvailable(document);
    return true;
}
bool Library::addReader(Reader *reader) {
    return readers.add(reader);
}
const Loan *Library::findLoan(const std::string &id) const {
    for (const auto &loan : loans) {
        if (loan.getId() == id) {
            return &loan;
        }
    }
    return nullptr;
}
bool Library::readerHasOverdue(const Reader *reader, const Date &today) const {
    for (const auto &loan : loans) {
        if (loan.getReader() == reader && loan.isOverdue(today)) {
            return true;
        }
    }
    return false;
}
int Library::activeLoans(const Reader *reader) const {
    int activeLoanCount = 0;
    for (const auto &loan : loans) {
        if (loan.getReader() == reader && !loan.isReturned()) {
            ++activeLoanCount;
        }
    }
    return activeLoanCount;
}
bool Library::alreadyHasDocument(const Reader *reader, const Document *document) const {
    for (const auto &loan : loans) {
        if (loan.getReader() == reader && loan.getDocument() == document && !loan.isReturned()) {
            return true;
        }
    }
    return false;
}
int Library::activeDigitalReaders(const Document *document) const {
    int activeReaderCount = 0;
    for (const auto &loan : loans) {
        if (loan.getDocument() == document && !loan.isReturned()) {
            ++activeReaderCount;
        }
    }
    return activeReaderCount;
}
void Library::refreshAvailable(Document *document) {
    if (document->isDigital()) {
        document->setAvailable(document->getMaxConcurrentReaders() - activeDigitalReaders(document));
    } else {
        int availableCopies = 0;
        for (const auto &branchEntry : branches) {
            availableCopies += branchEntry.second.getAvailable(document->getId());
        }
        document->setAvailable(availableCopies);
    }
}
const Loan &Library::borrow(const std::string &rid, const std::string &did, const Date &today, const std::string &branchId) {
    expireDigitalLoans(today);
    Reader *reader = readers.find(rid);
    if (!reader) {
        throw std::runtime_error("Khong tim thay ban doc");
    }
    Document *document = documents.find(did);
    if (!document) {
        throw std::runtime_error("Khong tim thay tai lieu");
    }
    if (!reader->canBorrow(today)) {
        throw std::runtime_error("The ban doc da het han hoac khach chua du tien coc");
    }
    if (readerHasOverdue(reader, today)) {
        throw std::runtime_error("Ban doc dang co phieu qua han chua tra");
    }
    if (activeLoans(reader) >= reader->getMaxItems()) {
        throw std::runtime_error("Ban doc da dat gioi han so tai lieu");
    }
    if (!document->canTakeHome()) {
        throw std::runtime_error("Tai lieu chi duoc doc tai cho");
    }
    if (alreadyHasDocument(reader, document)) {
        throw std::runtime_error("Ban doc dang muon tai lieu nay");
    }
    if (document->isDigital()) {
        if (activeDigitalReaders(document) >= document->getMaxConcurrentReaders()) {
            throw std::runtime_error("EBook da dat so nguoi doc dong thoi");
        }
    } else {
        Branch *sourceBranch = findBranch(branchId);
        if (!sourceBranch) {
            throw std::runtime_error("Chi nhanh khong ton tai");
        }
        if (sourceBranch->getAvailable(did) <= 0) {
            throw std::runtime_error("Chi nhanh khong con ban tai lieu");
        }
    }
    Date dueDate = today + document->getLoanDays() * reader->getLoanFactor();
    std::ostringstream loanId;
    loanId << "L";
    loanId.width(6);
    loanId.fill('0');
    loanId << nextLoanNumber++;
    loans.emplace_back(loanId.str(), reader, document, today, dueDate, document->isDigital() ? "" : branchId);
    if (!document->isDigital()) {
        findBranch(branchId)->changeAvailable(did, -1);
    }
    refreshAvailable(document);
    return loans.back();
}
long Library::giveBack(const std::string &loanId, const Date &returnedDate, const std::string &returnBranch) {
    auto loanPosition = std::find_if(loans.begin(), loans.end(), [&](const Loan &loan) {
        return loan.getId() == loanId;
    });
    if (loanPosition == loans.end()) {
        throw std::runtime_error("Khong tim thay phieu muon");
    }
    if (loanPosition->isReturned()) {
        throw std::runtime_error("Phieu muon da dong");
    }
    Document *document = loanPosition->getDocument();
    if (returnedDate < loanPosition->getBorrowed()) {
        throw std::runtime_error("Ngay tra truoc ngay muon");
    }
    if (!document->isDigital()) {
        Branch *receivingBranch = findBranch(returnBranch);
        if (!receivingBranch) {
            throw std::runtime_error("Chi nhanh nhan tra khong ton tai");
        }
        int availableCopiesAcrossBranches = 0;
        for (const auto &branchEntry : branches) {
            availableCopiesAcrossBranches += branchEntry.second.getAvailable(document->getId());
        }
        if (availableCopiesAcrossBranches >= document->getTotalCopies()) {
            throw std::runtime_error("So ban tra vuot tong so ban");
        }
        receivingBranch->changeAvailable(document->getId(), 1);
    }
    int lateDays = loanPosition->daysLate(returnedDate);
    long fee = document->isDigital() ? 0L : loanPosition->getReader()->fineFor(lateDays);
    loanPosition->close(returnedDate, document->isDigital() ? "" : returnBranch);
    refreshAvailable(document);
    return fee;
}
void Library::expireDigitalLoans(const Date &today) {
    for (auto &loan : loans) {
        if (!loan.isReturned() && loan.getDocument()->isDigital() && loan.getDue() < today) {
            loan.expire();
            refreshAvailable(loan.getDocument());
        }
    }
}
std::vector<const Loan *> Library::overdue(const Date &today) {
    expireDigitalLoans(today);
    std::vector<const Loan *> overdueLoans;
    for (const auto &loan : loans) {
        if (loan.isOverdue(today)) {
            overdueLoans.push_back(&loan);
        }
    }
    return overdueLoans;
}
void Library::transferCopies(const std::string &did, const std::string &from, const std::string &to, int quantity) {
    Document *document = documents.find(did);
    Branch *sourceBranch = findBranch(from);
    Branch *targetBranch = findBranch(to);
    if (!document || document->isDigital()) {
        throw std::runtime_error("Tai lieu vat ly khong ton tai");
    }
    if (!sourceBranch || !targetBranch) {
        throw std::runtime_error("Chi nhanh khong ton tai");
    }
    if (from == to || quantity <= 0) {
        throw std::invalid_argument("Thong tin dieu chuyen khong hop le");
    }
    if (sourceBranch->getAvailable(did) < quantity) {
        throw std::runtime_error("Chi nhanh nguon khong du ban kha dung");
    }
    sourceBranch->changeAvailable(did, -quantity);
    targetBranch->changeAvailable(did, quantity);
    refreshAvailable(document);
}
bool Library::removeDocument(const std::string &id) {
    Document *document = documents.find(id);
    if (!document) {
        return false;
    }
    for (const auto &loan : loans) {
        if (loan.getDocument() == document && !loan.isReturned()) {
            return false;
        }
    }
    loans.erase(std::remove_if(loans.begin(), loans.end(), [&](const Loan &loan) { return loan.getDocument() == document; }), loans.end());
    for (auto &branchEntry : branches) {
        branchEntry.second.setAvailable(id, 0);
    }
    return documents.remove(id);
}
bool Library::removeReader(const std::string &id) {
    Reader *reader = readers.find(id);
    if (!reader) {
        return false;
    }
    for (const auto &loan : loans) {
        if (loan.getReader() == reader && !loan.isReturned()) {
            return false;
        }
    }
    loans.erase(std::remove_if(loans.begin(), loans.end(), [&](const Loan &loan) { return loan.getReader() == reader; }), loans.end());
    return readers.remove(id);
}
bool Library::save(const std::string &dir) const {
    auto write = [&](const std::string &fileName, auto writeContents) {
        std::ofstream output(path(dir, fileName));
        if (!output) {
            return false;
        }
        writeContents(output);
        return static_cast<bool>(output);
    };
    if (!write("documents.txt", [&](std::ostream &output) {
            for (auto *document : documents.filter([](Document *) { return true;})) {
                document->save(output);
                output << '\n';
            }
        })) {
        return false;
    }
    if (!write("readers.txt", [&](std::ostream &output) {
            for (auto *reader : readers.filter([](Reader *) { return true; })) {
                reader->save(output);
                output << '\n';
            }
        })) {
        return false;
    }
    if (!write("branches.txt", [&](std::ostream &output) {
            for (const auto &branchEntry : branches) {
                output << branchEntry.first << ';' << branchEntry.second.getName() << '\n';
            }
        })) {
        return false;
    }
    if (!write("inventory.txt", [&](std::ostream &output) {
            for (const auto &branchEntry : branches) {
                for (const auto &inventoryEntry : branchEntry.second.getInventory()) {
                    output << branchEntry.first << ';' << inventoryEntry.first << ';' << inventoryEntry.second << '\n';
                }
            }
        })) {
        return false;
    }
    return write("loans.txt", [&](std::ostream &output) {
        for (const auto &loan : loans) {
            output << loan.getId() << ';' << loan.getReader()->getId() << ';' << loan.getDocument()->getId() << ';' << loan.getBorrowed() << ';' << loan.getDue() << ';';
            if (loan.isExpired()) {
                output << loan.getDue();
            } else if (loan.isReturned()) {
                output << loan.getReturned();
            } else {
                output << '-';
            }
            output << ';' << loan.getBorrowedBranch() << ';' << loan.getReturnedBranch() << ';' << (loan.isExpired() ? 1 : 0) << '\n';
        }
    });
}
bool Library::load(const std::string &dir) {
    loans.clear();
    readers.clear();
    documents.clear();
    branches.clear();
    nextLoanNumber = 1;
    auto loadLines = [&](const std::string &fileName, auto processLine) {
        std::ifstream input(path(dir, fileName));
        if (!input) {
            std::cerr << path(dir, fileName) << ":0: Khong mo duoc file\n";
            return;
        }
        std::string line;
        std::size_t lineNumber = 0;
        while (std::getline(input, line)) {
            ++lineNumber;
            if (skip(line)) {
                continue;
            }
            try {
                processLine(trim(line));
            } catch (const std::exception &exception) {
                std::cerr << path(dir, fileName) << ":" << lineNumber << ": " << exception.what() << '\n';
            }
        }
    };
    loadLines("branches.txt", [&](const std::string &line) {
        auto parsedFields = fields(line);
        if (parsedFields.size() != 2 || !addBranch(parsedFields[0], parsedFields[1])) {
            throw std::invalid_argument("Dong chi nhanh khong hop le/trung ma");
        }
    });
    if (branches.empty()) {
        addBranch("MAIN", "Chi nhanh chinh");
    }
    loadLines("documents.txt", [&](const std::string &line) {
        std::unique_ptr<Document> document(parseDocument(line));
        std::string documentId = document->getId();
        bool isDigital = document->isDigital();
        int totalCopies = document->getTotalCopies();
        if (!documents.add(document.get())) {
            throw std::invalid_argument("Trung ma tai lieu");
        }
        document.release();
        if (!isDigital) {
            auto firstBranch = branches.begin();
            firstBranch->second.setAvailable(documentId, totalCopies);
        }
    });
    const FinePolicy *policies[3] = {&perDay, &noFine, &progressive};
    loadLines("readers.txt", [&](const std::string &line) {
        std::unique_ptr<Reader> reader(parseReader(line, policies));
        if (!readers.add(reader.get())) {
            throw std::invalid_argument("Trung ma ban doc");
        }
        reader.release();
    });
    std::ifstream inventoryProbe(path(dir, "inventory.txt"));
    const bool hasInventoryFile = inventoryProbe.good();
    loadLines("inventory.txt", [&](const std::string &line) {
        auto parsedFields = fields(line);
        if (parsedFields.size() != 3) {
            throw std::invalid_argument("Dong inventory can 3 truong");
        }
        Branch *branch = findBranch(parsedFields[0]);
        Document *document = documents.find(parsedFields[1]);
        if (!branch || !document || document->isDigital()) {
            throw std::invalid_argument("Chi nhanh/tai lieu inventory khong hop le");
        }
        std::size_t parsedLength = 0;
        int availableCopies = std::stoi(parsedFields[2], &parsedLength);
        if (parsedLength != parsedFields[2].size() || availableCopies < 0) {
            throw std::invalid_argument("So luong inventory khong hop le");
        }
        branch->setAvailable(parsedFields[1], availableCopies);
    });
    loadLines("loans.txt", [&](const std::string &line) {
        Loan loan = parseLoan(line, readers, documents);
        if (findLoan(loan.getId())) {
            throw std::invalid_argument("Trung ma phieu");
        }
        if (!loan.isReturned()) {
            int readerActive = activeLoans(loan.getReader());
            if (readerActive >= loan.getReader()->getMaxItems()) {
                throw std::invalid_argument("Ban doc vuot gioi han phieu dang muon");
            }
            if (alreadyHasDocument(loan.getReader(), loan.getDocument())) {
                throw std::invalid_argument("Ban doc co phieu trung tai lieu");
            }
            if (loan.getDocument()->isDigital()) {
                if (activeDigitalReaders(loan.getDocument()) >= loan.getDocument()->getMaxConcurrentReaders()) {
                    throw std::invalid_argument("EBook vuot so nguoi doc dong thoi");
                }
            } else {
                std::string sourceBranchId = loan.getBorrowedBranch();
                if (sourceBranchId.empty()) {
                    sourceBranchId = branches.begin()->first;
                }
                Branch *sourceBranch = findBranch(sourceBranchId);
                if (!sourceBranch) {
                    throw std::invalid_argument("Chi nhanh muon khong ton tai");
                }
                if (!hasInventoryFile) {
                    if (sourceBranch->getAvailable(loan.getDocument()->getId()) <= 0) {
                        throw std::invalid_argument("So phieu dang muon vuot ton kho");
                    }
                    sourceBranch->changeAvailable(loan.getDocument()->getId(), -1);
                }
            }
        }
        loans.push_back(loan);
    });
    for (const auto &loan : loans) {
        if (loan.getId().size() > 1 && loan.getId()[0] == 'L') {
            try {
                unsigned long loanNumber = std::stoul(loan.getId().substr(1));
                if (loanNumber >= nextLoanNumber) {
                    nextLoanNumber = loanNumber + 1;
                }
            } catch (...) {
            }
        }
    }
    for (auto *document : documents.filter([](Document *) { return true; })) {
        if (!document->isDigital()) {
            int availableCopies = 0;
            int activeLoansForDocument = 0;
            for (const auto &branchEntry : branches) {
                availableCopies += branchEntry.second.getAvailable(document->getId());
            }
            for (const auto &loan : loans) {
                if (loan.getDocument() == document && !loan.isReturned()) {
                    ++activeLoansForDocument;
                }
            }
            if (availableCopies + activeLoansForDocument != document->getTotalCopies()) {
                std::cerr << "inventory: tong ban kha dung + dang muon khong khop tong ban tai lieu " << document->getId() << '\n';
            }
        }
        try {
            refreshAvailable(document);
        } catch (const std::exception &exception) {
            std::cerr << path(dir, "inventory.txt") << ":0: " << exception.what() << " (tai lieu " << document->getId() << "), bo qua ton kho sai\n";
        }
    }
    return true;
}
