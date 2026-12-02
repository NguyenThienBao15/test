#include "Book.h"

#include <ostream>
#include <stdexcept>

Book::Book(const std::string &id, const std::string &title, int year, int totalCopies, const std::string &author, const std::string &publisher) : Document(id, title, year, totalCopies), author(author), publisher(publisher) {
    if (author.empty() || publisher.empty()) {
        throw std::invalid_argument("Tac gia/nha xuat ban rong");
    }
}
void Book::save(std::ostream &out) const {
    out << getKind() << ';' << id << ';' << title << ';' << year << ';' << totalCopies << ';' << author << ';' << publisher;
}
void Book::print(std::ostream &out) const {
    Document::print(out);
    out << " | Tac gia: " << author << " | NXB: " << publisher;
}
