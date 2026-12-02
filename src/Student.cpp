#include "Student.h"

#include <ostream>
#include <stdexcept>

Student::Student(const std::string &readerId, const std::string &fullName, const Date &expiryDate, const std::string &facultyName, const FinePolicy *finePolicy) : Reader(readerId, fullName, expiryDate, finePolicy), faculty(facultyName) {
    if (facultyName.empty()) {
        throw std::invalid_argument("Khoa rong");
    }
}
void Student::save(std::ostream &out) const {
    out << getKind() << ';' << getId() << ';' << getName() << ';' << getExpiry() << ';' << faculty;
}
void Student::print(std::ostream &out) const {
    Reader::print(out);
    out << " | Khoa: " << faculty;
}
