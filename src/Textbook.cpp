#include "Textbook.h"

#include <ostream>
#include <stdexcept>

Textbook::Textbook(const std::string &id, const std::string &title, int year, int totalCopies, const std::string &author, const std::string &publisher, const std::string &courseCode) : Book(id, title, year, totalCopies, author, publisher), course(courseCode) {
    if (courseCode.empty()) {
        throw std::invalid_argument("Ma hoc phan rong");
    }
}
void Textbook::save(std::ostream &out) const {
    Book::save(out);
    out << ';' << course;
}
void Textbook::print(std::ostream &out) const {
    Book::print(out);
    out << " | Ma hoc phan: " << course;
}
