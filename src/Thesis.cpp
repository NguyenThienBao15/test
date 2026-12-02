#include "Thesis.h"

#include <ostream>
#include <stdexcept>

Thesis::Thesis(const std::string &id, const std::string &title, int year, int totalCopies, const std::string &authorName, const std::string &supervisorName) : Document(id, title, year, totalCopies), author(authorName), supervisor(supervisorName) {
    if (authorName.empty() || supervisorName.empty()) {
        throw std::invalid_argument("Tac gia/nguoi huong dan rong");
    }
}
void Thesis::save(std::ostream &out) const {
    out << getKind() << ';' << id << ';' << title << ';' << year << ';' << totalCopies << ';' << author << ';' << supervisor;
}
void Thesis::print(std::ostream &out) const {
    Document::print(out);
    out << " | Tac gia: " << author << " | Huong dan: " << supervisor << " | Chi doc tai cho";
}
