#include "Lecturer.h"

#include <ostream>
#include <stdexcept>

Lecturer::Lecturer(const std::string &readerId, const std::string &fullName, const Date &expiryDate, const std::string &departmentName, const FinePolicy *finePolicy) : Reader(readerId, fullName, expiryDate, finePolicy), department(departmentName) {
    if (departmentName.empty()) {
        throw std::invalid_argument("Bo mon rong");
    }
}
void Lecturer::save(std::ostream &out) const {
    out << getKind() << ';' << getId() << ';' << getName() << ';' << getExpiry() << ';' << department;
}
void Lecturer::print(std::ostream &out) const {
    Reader::print(out);
    out << " | Bo mon: " << department;
}
