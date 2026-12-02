#include "ReferenceBook.h"

#include <ostream>

void ReferenceBook::save(std::ostream &out) const {
    Book::save(out);
}
void ReferenceBook::print(std::ostream &out) const {
    Book::print(out);
    out << " | Chi doc tai cho";
}
