#include "Magazine.h"

#include <ostream>
#include <stdexcept>

Magazine::Magazine(const std::string &id, const std::string &title, int year, int totalCopies, int issueNumber, int issueMonth) : Document(id, title, year, totalCopies), issue(issueNumber), month(issueMonth) {
    if (issueNumber < 0 || issueMonth < 1 || issueMonth > 12) {
        throw std::invalid_argument("So phat hanh/thang khong hop le");
    }
}
void Magazine::save(std::ostream &out) const {
    out << getKind() << ';' << id << ';' << title << ';' << year << ';' << totalCopies << ';' << issue << ';' << month;
}
void Magazine::print(std::ostream &out) const {
    Document::print(out);
    out << " | So phat hanh: " << issue << " | Thang: " << month;
}
