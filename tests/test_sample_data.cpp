#include "Library.h"
#include "Report.h"

#include <cassert>
#include <filesystem>
#include <iostream>
#include <map>
#include <sstream>
#include <string>

struct CerrCapture { 
    std::ostringstream buf;
    std::streambuf *old;
    CerrCapture() : old(std::cerr.rdbuf(buf.rdbuf())) {

    }
    ~CerrCapture() {
        std::cerr.rdbuf(old);
    }
};

int main() {
    const Date today(28, 11, 2026);
    Library lib;
    {
        CerrCapture cap;
        assert(lib.load("data"));
        assert(cap.buf.str().empty()); 
    }
    assert(lib.getDocuments().getSize() == 22);
    assert(lib.getReaders().getSize() == 10);
    assert(lib.getLoans().size() == 30);
    std::map<std::string, int> docKinds, readerKinds;
    for (Document *document : lib.getDocuments().filter([](Document *) { return true; })) {
        ++docKinds[document->getKind()];
    }
    for (Reader *reader : lib.getReaders().filter([](Reader *) { return true; })) {
        ++readerKinds[reader->getKind()];
    }
    assert(docKinds["BOOK"] == 6 && docKinds["TEXTBOOK"] == 4 && docKinds["REFERENCE"] == 3);
    assert(docKinds["MAGAZINE"] == 3 && docKinds["THESIS"] == 3 && docKinds["EBOOK"] == 3);
    assert(readerKinds["STUDENT"] == 4 && readerKinds["LECTURER"] == 3 && readerKinds["GUEST"] == 3);
    int returned = 0, open = 0, expired = 0;
    for (const Loan &loan : lib.getLoans()) {
        if (loan.isExpired()) {
            ++expired;
        } else if (loan.isReturned()) {
            ++returned;
        } else {
            ++open;
        }
    }
    assert(returned == 18 && open == 11 && expired == 1);
    for (Document *document : lib.getDocuments().filter([](Document *item) { 
        return !item->isDigital(); 
    })) {
        int active = 0;
        for (const Loan &loan : lib.getLoans()) {
            if (loan.getDocument() == document && !loan.isReturned()) {
                ++active;
            }
        }
        assert(document->getAvailable() >= 0 && document->getAvailable() <= document->getTotalCopies());
        assert(document->getAvailable() + active == document->getTotalCopies());
    }
    Report report(lib);
    auto od = report.overdueList(today);
    assert(od.size() == 5);
    const char *ids[] = {"P0015", "P0021", "P0018", "P0023", "P0022"};
    const int late[] = {24, 20, 16, 15, 4};
    const long fee[] = {48000, 40000, 0, 31000, 8000};
    for (std::size_t rowIndex = 0; rowIndex < 5; ++rowIndex) {
        assert(od[rowIndex].loan->getId() == ids[rowIndex]);
        assert(od[rowIndex].daysLate == late[rowIndex]);
        assert(od[rowIndex].fine == fee[rowIndex]);
    }
    auto fines = report.finesByMonth(2026);
    for (int monthIndex = 0; monthIndex < 12; ++monthIndex) {
        const long expectedFine = monthIndex == 7   ? 8000 : monthIndex == 8 ? 22000 : monthIndex == 9 ? 48000 : monthIndex == 10 ? 34000 : 0;
        assert(fines[static_cast<std::size_t>(monthIndex)] == expectedFine);
    }
    auto top = report.topBorrowed(5);
    const char *topIds[] = {"B001", "B002", "B003", "T002", "B004"};
    const int topCount[] = {3, 3, 3, 3, 2};
    assert(top.size() == 5);
    for (std::size_t rowIndex = 0; rowIndex < 5; ++rowIndex) {
        assert(top[rowIndex].doc->getId() == topIds[rowIndex] && top[rowIndex].count == topCount[rowIndex]);
    }
    auto active = report.activeLoansPerReader();
    std::map<std::string, int> byReader;
    for (const auto &readerLoanCount : active) {
        byReader[readerLoanCount.reader->getId()] = readerLoanCount.active;
    }
    assert(byReader["GV002"] == 2 && byReader["GV003"] == 2 && byReader["KH003"] == 0 && byReader["SV004"] == 1);
    assert(report.crossBranchReturns() == 5);
    auto eb = report.ebookStats();
    assert(eb.size() == 3);
    assert(eb[0].doc->getId() == "E001" && eb[0].totalLoans == 2 && eb[0].active == 1 && eb[0].expired == 0);
    assert(eb[1].doc->getId() == "E002" && eb[1].totalLoans == 1 && eb[1].active == 0 && eb[1].expired == 1);
    bool refused = false;
    try {
        lib.borrow("SV003", "B001", today, "BR01");
    } catch (const std::runtime_error &) {
        refused = true;
    } 
    assert(refused);
    refused = false;
    try {
        lib.borrow("SV004", "B001", today, "BR01");
    } catch (const std::runtime_error &) {
        refused = true;
    } 
    assert(refused);
    refused = false;
    try {
        lib.borrow("KH003", "B001", today, "BR01");
    } catch (const std::runtime_error &) {
        refused = true;
    } 
    assert(refused);
    assert(lib.borrow("KH002", "B002", today, "BR02").getDue() == Date(12, 12, 2026)); 
    Library fresh;
    assert(fresh.load("data"));
    const auto dir = std::filesystem::temp_directory_path() / "library_roundtrip_test";
    std::filesystem::remove_all(dir);
    std::filesystem::create_directories(dir);
    assert(fresh.save(dir.string()));
    Library again;
    {
        CerrCapture cap;
        assert(again.load(dir.string()));
        assert(cap.buf.str().empty());
    }
    assert(again.getDocuments().getSize() == 22 && again.getReaders().getSize() == 10 && again.getLoans().size() == 30);
    Report r1(fresh), r2(again);
    assert(r1.overdueList(today).size() == r2.overdueList(today).size());
    assert(r1.finesByMonth(2026) == r2.finesByMonth(2026));
    assert(r1.crossBranchReturns() == r2.crossBranchReturns());
    std::filesystem::remove_all(dir);
    return 0;
}
