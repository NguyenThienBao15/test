#include "Book.h"
#include "Loan.h"
#include "Student.h"

#include <cassert>

int main() {
    PerDayFine perDayPolicy;
    Student student("S", "An", Date(31, 12, 2030), "CNTT", &perDayPolicy);
    Book book("B", "C++", 2020, 2, "A", "NXB");
    Loan loan("L1", &student, &book, Date(1, 1, 2026), Date(15, 1, 2026));
    assert(loan.daysLate(Date(18, 1, 2026)) == 3);
    assert(loan.isOverdue(Date(16, 1, 2026)));
    loan.close(Date(18, 1, 2026));
    assert(loan.isReturned() && !loan.isOverdue(Date(20, 1, 2026)));
}
