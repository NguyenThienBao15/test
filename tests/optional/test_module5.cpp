#include "Book.h"
#include "EBook.h"
#include "Guest.h"
#include "Library.h"
#include "Student.h"
#include <cassert>
#include <stdexcept>
int main() {
    Library lib;
    assert(lib.addBranch("A", "Co so A"));
    assert(lib.addBranch("B", "Co so B"));
    assert(lib.addDocument(new Book("B1", "C++", 2020, 2, "Tac gia", "NXB"), "A"));
    assert(
        lib.addReader(new Student("S1", "An", Date(31, 12, 2030), "CNTT", lib.getStudentPolicy())));
    assert(lib.addReader(
        new Student("S2", "Binh", Date(31, 12, 2030), "CNTT", lib.getStudentPolicy())));
    const Loan &physical = lib.borrow("S1", "B1", Date(1, 1, 2026), "A");
    assert(lib.getDocuments().find("B1")->getAvailable() == 1);
    long fee = lib.giveBack(physical.getId(), Date(20, 1, 2026), "B");
    assert(fee == 10000);
    assert(lib.getDocuments().find("B1")->getAvailable() == 2);
    lib.transferCopies("B1", "B", "A", 1);
    assert(lib.findBranch("A")->getAvailable("B1") == 2);

    assert(lib.addDocument(new EBook("E1", "Sach so", 2024, 0, "Tac gia", 1, 7), ""));
    const Loan &digital = lib.borrow("S1", "E1", Date(1, 1, 2026));
    bool capacityRejected = false;
    try {
        lib.borrow("S2", "E1", Date(1, 1, 2026));
    } catch (const std::exception &) {
        capacityRejected = true;
    }
    assert(capacityRejected);
    assert(lib.giveBack(digital.getId(), Date(12, 1, 2026)) == 0); // EBook khong phat tre
    assert(lib.getDocuments().find("E1")->getAvailable() == 1);

    const Loan &expiring = lib.borrow("S1", "E1", Date(1, 2, 2026));
    (void)expiring;
    lib.expireDigitalLoans(Date(9, 2, 2026));
    assert(lib.getDocuments().find("E1")->getAvailable() == 1);
}
