#include "Book.h"
#include "EBook.h"
#include "Guest.h"
#include "Lecturer.h"
#include "Library.h"
#include "Magazine.h"
#include "ReferenceBook.h"
#include "Student.h"
#include "Textbook.h"

#include <cassert>
#include <stdexcept>
#include <string>

static void expectRefused(Library &lib, const char *reader, const char *doc, const Date &today, const char *branch, const char *needle) {
    const std::size_t loansBefore = lib.getLoans().size();
    const Document *document = lib.getDocuments().find(doc);
    const int availableBefore = document ? document->getAvailable() : -1;
    bool refused = false;
    try {
        lib.borrow(reader, doc, today, branch);
    } catch (const std::runtime_error &exception) {
        refused = true;
        assert(std::string(exception.what()).find(needle) != std::string::npos);
    }
    assert(refused);
    assert(lib.getLoans().size() == loansBefore);
    if (document) {
        assert(document->getAvailable() == availableBefore);
    }
}

int main() {
    Library lib;
    assert(lib.addBranch("A", "Co so A"));
    assert(lib.addDocument(new Book("B1", "Mot ban", 2020, 1, "Tac gia", "NXB"), "A"));
    assert(lib.addDocument(new Book("B2", "Sach 2", 2020, 3, "Tac gia", "NXB"), "A"));
    assert(lib.addDocument(new Book("B3", "Sach 3", 2020, 3, "Tac gia", "NXB"), "A"));
    assert(lib.addDocument(new Book("B4", "Sach 4", 2020, 3, "Tac gia", "NXB"), "A"));
    assert(lib.addDocument(new Textbook("T1", "Giao trinh", 2023, 3, "Tac gia", "NXB", "COMP101704"), "A"));
    assert(lib.addDocument(new Magazine("M1", "Tap chi", 2026, 3, 1, 1), "A"));
    assert(lib.addDocument(new ReferenceBook("R1", "Tu dien", 2015, 1, "Tac gia", "NXB"), "A"));
    assert(lib.addDocument(new EBook("E1", "EBook", 2024, 0, "Tac gia", 1, 7), ""));
    const Date farFuture(31, 12, 2030);
    assert(lib.addReader(new Student("S1", "An", farFuture, "CNTT", lib.getStudentPolicy())));
    assert(lib.addReader(new Student("S2", "Binh", Date(1, 1, 2026), "CNTT", lib.getStudentPolicy()))); 
    assert(lib.addReader(new Student("S3", "Chi", farFuture, "CNTT", lib.getStudentPolicy())));
    assert(lib.addReader(new Lecturer("L1", "Dung", farFuture, "KHMT", lib.getLecturerPolicy())));
    assert(lib.addReader(new Guest("G1", "Em", farFuture, 50000, lib.getGuestPolicy()))); 
    assert(lib.addReader(new Guest("G2", "Phuc", farFuture, 100000, lib.getGuestPolicy()))); 
    assert(lib.addReader(new Guest("G3", "Giang", farFuture, 200000, lib.getGuestPolicy())));
    const Date day(10, 1, 2026);
    expectRefused(lib, "XX", "B2", day, "A", "Khong tim thay ban doc");
    expectRefused(lib, "S1", "XX", day, "A", "Khong tim thay tai lieu");
    expectRefused(lib, "S2", "B2", day, "A", "het han");
    assert(lib.addReader(new Student("S4", "Hoa", Date(10, 1, 2026), "CNTT", lib.getStudentPolicy())));
    const std::string edge = lib.borrow("S4", "B2", Date(10, 1, 2026), "A").getId(); 
    assert(lib.giveBack(edge, Date(11, 1, 2026), "A") == 0);
    expectRefused(lib, "S4", "B3", Date(11, 1, 2026), "A", "het han"); 
    const std::string overdueLoan = lib.borrow("S1", "B2", Date(1, 1, 2026), "A").getId(); 
    lib.borrow("S1", "B3", Date(2, 1, 2026), "A");
    expectRefused(lib, "S1", "B4", Date(16, 1, 2026), "A", "qua han");
    assert(lib.borrow("S1", "B4", Date(15, 1, 2026), "A").getDue() == Date(29, 1, 2026)); 
    assert(lib.giveBack(overdueLoan, Date(16, 1, 2026), "A") == 2000);
    assert(lib.borrow("S1", "T1", Date(16, 1, 2026), "A").getDue() == Date(15, 2, 2026)); 
    lib.borrow("G2", "B2", day, "A");
    lib.borrow("G2", "B3", day, "A");
    expectRefused(lib, "G2", "B4", day, "A", "gioi han");
    expectRefused(lib, "S3", "R1", day, "A", "tai cho");
    lib.borrow("L1", "B1", day, "A");
    expectRefused(lib, "S3", "B1", day, "A", "khong con ban");
    lib.borrow("S3", "E1", day);
    expectRefused(lib, "L1", "E1", day, "", "dong thoi");
    expectRefused(lib, "S3", "B2", day, "Z", "Chi nhanh"); 
    lib.borrow("S3", "B2", day, "A");
    expectRefused(lib, "S3", "B2", day, "A", "tai lieu nay");
    expectRefused(lib, "S3", "E1", day, "", "tai lieu nay");
    expectRefused(lib, "G1", "B4", day, "A", "coc");
    Library lib3;
    lib3.addBranch("A", "A");
    lib3.addDocument(new Book("B", "Sach", 2020, 5, "T", "N"), "A");
    lib3.addDocument(new Textbook("T", "Giao trinh", 2023, 5, "T", "N", "COMP101704"), "A");
    lib3.addDocument(new Magazine("M", "Tap chi", 2026, 5, 1, 1), "A");
    lib3.addReader(new Lecturer("GV", "G", farFuture, "K", lib3.getLecturerPolicy()));
    lib3.addReader(new Guest("KH", "K", farFuture, 100000, lib3.getGuestPolicy()));
    lib3.addReader(new Student("SV", "S", farFuture, "K", lib3.getStudentPolicy()));
    assert(lib3.borrow("GV", "T", Date(1, 3, 2026), "A").getDue() == Date(30, 4, 2026)); 
    assert(lib3.borrow("GV", "B", Date(1, 3, 2026), "A").getDue() == Date(29, 3, 2026)); 
    assert(lib3.borrow("KH", "M", Date(1, 3, 2026), "A").getDue() == Date(8, 3, 2026)); 
    assert(lib3.borrow("SV", "B", Date(1, 3, 2026), "A").getDue() == Date(15, 3, 2026)); 
    lib3.addReader(new Student("SV2", "S", farFuture, "K", lib3.getStudentPolicy()));
    assert(lib3.borrow("SV2", "T", Date(31, 12, 2026), "A").getDue() == Date(30, 1, 2027));
    Library lib2;
    lib2.addBranch("A", "A");
    lib2.addDocument(new Book("B", "S", 2020, 8, "T", "N"), "A");
    lib2.addReader(new Student("SV", "S", farFuture, "K", lib2.getStudentPolicy()));
    lib2.addReader(new Lecturer("GV", "G", farFuture, "K", lib2.getLecturerPolicy()));
    lib2.addReader(new Guest("KH", "K", farFuture, 100000, lib2.getGuestPolicy()));
    struct Case {
        const char *reader;
        int late;
        long fee;
    };
    const Case cases[] = {{"SV", 0, 0}, {"SV", 5, 10000}, {"KH", 0, 0}, {"KH", 7, 7000}, {"KH", 8, 10000}, {"KH", 10, 16000}, {"GV", 30, 0},                      };
    const Date start(1, 6, 2026);
    for (const auto &testCase : cases) {
        const Loan &loan = lib2.borrow(testCase.reader, "B", start, "A");
        const std::string loanId = loan.getId();
        const Date dueDate = loan.getDue();
        assert(lib2.giveBack(loanId, dueDate + testCase.late, "A") == testCase.fee);
    }
    const std::string id = lib2.borrow("SV", "B", Date(1, 9, 2026), "A").getId();
    bool threw = false;
    try {
        lib2.giveBack(id, Date(31, 8, 2026), "A");
    } catch (const std::runtime_error &) {
        threw = true;
    }
    assert(threw);
    threw = false;
    try {
        lib2.giveBack("khong-co", Date(1, 9, 2026), "A");
    } catch (const std::runtime_error &) {
        threw = true;
    }
    assert(threw);
    lib2.giveBack(id, Date(2, 9, 2026), "A");
    threw = false;
    try {
        lib2.giveBack(id, Date(3, 9, 2026), "A");
    } catch (const std::runtime_error &) {
        threw = true;
    }
    assert(threw);
    return 0;
}
