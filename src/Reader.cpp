#include "Reader.h"

#include <ostream>
#include <stdexcept>

Reader::Reader(const std::string &readerId, const std::string &fullName, const Date &expiryDate, const FinePolicy *finePolicy) : id(readerId), name(fullName), expiry(expiryDate), policy(finePolicy) {
    if (readerId.empty() || fullName.empty() || !finePolicy) {
        throw std::invalid_argument("Thong tin ban doc/policy khong hop le");
    }
}
void Reader::setPolicy(const FinePolicy *finePolicy) {
    if (!finePolicy) {
        throw std::invalid_argument("FinePolicy null");
    }
    policy = finePolicy;
}
void Reader::print(std::ostream &out) const {
    out << id << " | " << getKind() << " | " << name << " | HSD: " << expiry << " | Phat: " << policy->getName();
}
std::ostream &operator<<(std::ostream &out, const Reader &reader) {
    reader.print(out);
    return out;
}
