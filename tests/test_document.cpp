#include "Book.h"
#include "EBook.h"
#include "Factories.h"
#include "Magazine.h"
#include "ReferenceBook.h"
#include "Textbook.h"
#include "Thesis.h"

#include <cassert>
#include <memory>
#include <sstream>

int main() {
    std::unique_ptr<Document> book(parseDocument("BOOK;B1;C++;2020;3;A;NXB"));
    assert(book->getKind() == "BOOK" && book->getLoanDays() == 14);
    std::unique_ptr<Document> textbook(parseDocument("TEXTBOOK;T1;OOP;2023;10;B;NXB;COMP"));
    assert(textbook->getLoanDays() == 30);
    std::unique_ptr<Document> referenceBook(parseDocument("REFERENCE;R1;Tu dien;2015;1;C;NXB"));
    assert(!referenceBook->canTakeHome());
    std::unique_ptr<Document> ebook(parseDocument("EBOOK;E1;Digital;2024;Author;3;14"));
    assert(ebook->isDigital() && ebook->getMaxConcurrentReaders() == 3 && ebook->canTakeHome());
    std::ostringstream out;
    out << *ebook;
    assert(out.str().find("EBook") != std::string::npos);
}
