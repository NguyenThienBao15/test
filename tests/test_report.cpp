// Kiem thu Report (M6). Dung kich ban co ket qua tinh tay.
#include "Book.h"
#include "EBook.h"
#include "Guest.h"
#include "Lecturer.h"
#include "Library.h"
#include "Magazine.h"
#include "Report.h"
#include "Student.h"
#include "TableFormat.h"

#include <cassert>
#include <sstream>

int main() {
    assert(tbl::money(0) == "0");
    assert(tbl::money(1000) == "1.000");
    assert(tbl::money(1234567) == "1.234.567");
    assert(tbl::fit("abcdefghij", 6) == "abc...");
    Library lib;
    assert(lib.addBranch("A", "Co so A"));
    assert(lib.addBranch("B", "Co so B"));
    assert(lib.addDocument(new Book("B1", "C++ can ban", 2020, 3, "Nguyen A", "NXB"), "A"));
    assert(lib.addDocument(new Book("B2", "Java", 2021, 2, "Tran B", "NXB"), "A"));
    assert(lib.addDocument(new Magazine("M1", "Tap chi", 2026, 2, 45, 10), "B"));
    assert(lib.addDocument(new EBook("E1", "Sach so", 2024, 0, "Le C", 2, 7), ""));
    assert(lib.addReader(new Student("S1", "An", Date(31, 12, 2030), "CNTT", lib.getStudentPolicy())));
    assert(lib.addReader(new Lecturer("G1", "Binh", Date(31, 12, 2030), "KHMT", lib.getLecturerPolicy())));
    assert(lib.addReader(new Guest("K1", "Chi", Date(31, 12, 2030), 200000, lib.getGuestPolicy())));
    const std::string l1 = lib.borrow("G1", "B1", Date(1, 10, 2026), "A").getId();
    assert(lib.giveBack(l1, Date(20, 10, 2026), "A") == 0);
    const std::string l2 = lib.borrow("S1", "B1", Date(1, 11, 2026), "A").getId();
    const std::string l3 = lib.borrow("K1", "B2", Date(1, 11, 2026), "A").getId();
    const std::string l7 = lib.borrow("K1", "B1", Date(2, 11, 2026), "A").getId();
    assert(lib.giveBack(l2, Date(20, 11, 2026), "B") == 10000);
    assert(lib.giveBack(l3, Date(25, 11, 2026), "A") == 16000);
    assert(lib.giveBack(l7, Date(3, 11, 2026), "A") == 0);
    const std::string l4 = lib.borrow("S1", "M1", Date(1, 12, 2026), "B").getId();
    assert(lib.giveBack(l4, Date(12, 12, 2026), "B") == 8000);
    const std::string l5 = lib.borrow("S1", "E1", Date(1, 12, 2026)).getId();
    assert(lib.giveBack(l5, Date(3, 12, 2026)) == 0);
    lib.borrow("G1", "E1", Date(2, 12, 2026)); 
    lib.borrow("K1", "M1", Date(1, 12, 2026), "B"); 
    lib.borrow("S1", "B2", Date(1, 12, 2026), "A");
    Report report(lib);
    const Date today(20, 12, 2026);
    auto top = report.topBorrowed(2);
    assert(top.size() == 2);
    assert(top[0].doc->getId() == "B1" && top[0].count == 3);
    assert(top[1].doc->getId() == "B2" && top[1].count == 2);
    assert(report.topBorrowed(100).size() == 4);
    assert(Report(lib).topBorrowed(0).empty());
    auto od = report.overdueList(today);
    assert(od.size() == 2);
    assert(od[0].loan->getReader()->getId() == "K1" && od[0].daysLate == 12 && od[0].fine == 22000);
    assert(od[1].loan->getReader()->getId() == "S1" && od[1].daysLate == 5 && od[1].fine == 10000);
    assert(report.overdueList(Date(1, 1, 2026)).empty());
    auto fines = report.finesByMonth(2026);
    for (int monthIndex = 0; monthIndex < 12; ++monthIndex) {
        const long expected = (monthIndex == 10)   ? 26000 : (monthIndex == 11) ? 8000 : 0; 
        assert(fines[static_cast<std::size_t>(monthIndex)] == expected);
    }
    for (long monthlyFine : report.finesByMonth(2025)) {
        assert(monthlyFine == 0);
    }
    auto active = report.activeLoansPerReader();
    assert(active.size() == 3);
    assert(active[0].reader->getId() == "G1" && active[0].active == 0);
    assert(active[1].reader->getId() == "K1" && active[1].active == 1);
    assert(active[2].reader->getId() == "S1" && active[2].active == 1);
    auto eb = report.ebookStats();
    assert(eb.size() == 1);
    assert(eb[0].doc->getId() == "E1" && eb[0].capacity == 2 && eb[0].totalLoans == 2);
    assert(eb[0].active == 0 && eb[0].expired == 1);
    assert(report.crossBranchReturns() == 1); 
    auto bs = report.branchStats();
    assert(bs.size() == 2);
    assert(bs[0].branch->getId() == "A" && bs[0].titles == 2 && bs[0].copies == 3);
    assert(bs[0].borrowedHere == 5 && bs[0].returnedHere == 3);
    assert(bs[1].branch->getId() == "B" && bs[1].titles == 2 && bs[1].copies == 2);
    assert(bs[1].borrowedHere == 2 && bs[1].returnedHere == 2);
    std::ostringstream os;

    os << 7; 
    report.printTopBorrowed(os, 5);
    report.printOverdue(os, today);
    report.printFinesByMonth(os, 2026);
    report.printActiveLoansPerReader(os);
    report.printEBookStats(os);
    report.printBranchStats(os);
    report.printInventory(os);
    const std::string text = os.str();
    assert(text.find("22.000") != std::string::npos);
    assert(text.find("26.000") != std::string::npos);
    assert(text.find("PHIEU QUA HAN TAI NGAY 20/12/2026") != std::string::npos);
    assert(text.find("+---") != std::string::npos); 
    os.str("");
    os << 1.5 << ' ' << 255;
    assert(os.str() == "1.5 255"); 
    Library empty;
    Report r2(empty);
    std::ostringstream os2;
    r2.printTopBorrowed(os2, 5);
    r2.printOverdue(os2, today);
    r2.printActiveLoansPerReader(os2);
    r2.printEBookStats(os2);
    r2.printBranchStats(os2);
    r2.printInventory(os2);
    assert(os2.str().find("chua co phieu muon") != std::string::npos);
    return 0;
}
