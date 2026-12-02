#include "Guest.h"

#include <ostream>
#include <stdexcept>

Guest::Guest(const std::string &readerId, const std::string &fullName, const Date &expiryDate, long depositAmount, const FinePolicy *finePolicy) : Reader(readerId, fullName, expiryDate, finePolicy), deposit(depositAmount) {
    if (depositAmount < 0) {
        throw std::invalid_argument("Tien coc am");
    }
}
void Guest::save(std::ostream &out) const {
    out << getKind() << ';' << getId() << ';' << getName() << ';' << getExpiry() << ';' << deposit;
}
void Guest::print(std::ostream &out) const {
    Reader::print(out);
    out << " | Coc: " << deposit;
}
