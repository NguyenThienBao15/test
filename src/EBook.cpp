#include "EBook.h"

#include <ostream>
#include <stdexcept>

EBook::EBook(const std::string &id, const std::string &title, int year, int copies, const std::string &authorName, int maxConcurrentReaders, int loanDuration) : Document(id, title, year, copies), author(authorName), maxReaders(maxConcurrentReaders), loanDays(loanDuration) {
    if (authorName.empty() || maxConcurrentReaders <= 0 || loanDuration <= 0) {
        throw std::invalid_argument("Thong tin EBook khong hop le");
    }
}
void EBook::save(std::ostream &out) const {
    out << getKind() << ';' << id << ';' << title << ';' << year << ';' << author << ';' << maxReaders << ';' << loanDays;
}
void EBook::print(std::ostream &out) const {
    Document::print(out);
    out << " | EBook, tac gia: " << author << " | Doc dong thoi: " << maxReaders << " | Han doc: " << loanDays << " ngay";
}
