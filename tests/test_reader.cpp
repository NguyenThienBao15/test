#include "Guest.h"
#include "Lecturer.h"
#include "Student.h"
#include <cassert>
int main() {
    PerDayFine perDayPolicy;
    NoFine noFinePolicy;
    ProgressiveFine progressivePolicy;
    Student student("S", "An", Date(31, 12, 2027), "CNTT", &perDayPolicy);
    Lecturer lecturer("L", "Binh", Date(31, 12, 2030), "KHMT", &noFinePolicy);
    Guest guest("G", "Chi", Date(30, 6, 2027), 100000, &progressivePolicy);
    assert(student.getMaxItems() == 5 && lecturer.getMaxItems() == 10 && lecturer.getLoanFactor() == 2 && guest.getMaxItems() == 2);
    assert(student.fineFor(4) == 8000 && lecturer.fineFor(9) == 0 && guest.fineFor(10) == 16000);
    assert(!Guest("G2", "Chi", Date(1, 1, 2030), 99999, &progressivePolicy).canBorrow(Date(1, 1, 2027)));
}
