#include "FactoryFunctions.h"
#include "Book.h"
#include "EBook.h"
#include "Guest.h"
#include "Lecturer.h"
#include "Magazine.h"
#include "ReferenceBook.h"
#include "Student.h"
#include "Textbook.h"
#include "Thesis.h"

#include <climits>
#include <sstream>
#include <stdexcept>
#include <vector>

namespace {
    std::vector<std::string> split(const std::string &line) {
        std::vector<std::string> fields;
        std::string currentField;
        for (char character : line) {
            if (character == ';') {
                fields.push_back(currentField);
                currentField.clear();
            } else {
                currentField += character;
            }
        }
        fields.push_back(currentField);
        return fields;
    }
    int num(const std::string &text) {
        std::size_t parsedLength = 0;
        long long parsedNumber;
        try {
            parsedNumber = std::stoll(text, &parsedLength);
        } catch (...) {
            throw std::invalid_argument("Truong so khong hop le: " + text);
        }
        if (parsedLength != text.size() || parsedNumber < INT_MIN || parsedNumber > INT_MAX) {
            throw std::invalid_argument("Truong so khong hop le: " + text);
        }
        return static_cast<int>(parsedNumber);
    }
    long longNum(const std::string &text) {
        std::size_t parsedLength = 0;
        long parsedNumber;
        try {
            parsedNumber = std::stol(text, &parsedLength);
        } catch (...) {
            throw std::invalid_argument("So tien khong hop le");
        }
        if (parsedLength != text.size()) {
            throw std::invalid_argument("So tien khong hop le");
        }
        return parsedNumber;
    }
    Date date(const std::string &text) {
        std::istringstream input(text);
        Date parsedDate;
        char extra;
        if (!(input >> parsedDate) || (input >> extra)) {
            throw std::invalid_argument("Ngay khong hop le: " + text);
        }
        return parsedDate;
    }
} 
Document *parseDocument(const std::string &line) {
    auto fields = split(line);
    if (fields.empty()) {
        throw std::invalid_argument("Dong tai lieu rong");
    }
    if (fields[0] == "BOOK" && fields.size() == 7) {
        return new Book(fields[1], fields[2], num(fields[3]), num(fields[4]), fields[5], fields[6]);
    }
    if (fields[0] == "TEXTBOOK" && fields.size() == 8) {
        return new Textbook(fields[1], fields[2], num(fields[3]), num(fields[4]), fields[5], fields[6], fields[7]);
    }
    if (fields[0] == "REFERENCE" && fields.size() == 7) {
        return new ReferenceBook(fields[1], fields[2], num(fields[3]), num(fields[4]), fields[5], fields[6]);
    }
    if (fields[0] == "MAGAZINE" && fields.size() == 7) {
        return new Magazine(fields[1], fields[2], num(fields[3]), num(fields[4]), num(fields[5]), num(fields[6]));
    }
    if (fields[0] == "THESIS" && fields.size() == 7) {
        return new Thesis(fields[1], fields[2], num(fields[3]), num(fields[4]), fields[5], fields[6]);
    }
    if (fields[0] == "EBOOK" && fields.size() == 7) {
        return new EBook(fields[1], fields[2], num(fields[3]), 0, fields[4], num(fields[5]), num(fields[6]));
    }
    throw std::invalid_argument("Loai tai lieu/so truong khong hop le: " + fields[0]);
}
Reader *parseReader(const std::string &line, const FinePolicy *const finePolicies[3]) {
    if (!finePolicies || !finePolicies[0] || !finePolicies[1] || !finePolicies[2]) {
        throw std::invalid_argument("FinePolicy khong hop le");
    }
    auto fields = split(line);
    if (fields.size() != 5) {
        throw std::invalid_argument("Ban doc can 5 truong");
    }
    Date expiryDate = date(fields[3]);
    if (fields[0] == "STUDENT") {
        return new Student(fields[1], fields[2], expiryDate, fields[4], finePolicies[0]);
    }
    if (fields[0] == "LECTURER") {
        return new Lecturer(fields[1], fields[2], expiryDate, fields[4], finePolicies[1]);
    }
    if (fields[0] == "GUEST") {
        return new Guest(fields[1], fields[2], expiryDate, longNum(fields[4]), finePolicies[2]);
    }
    throw std::invalid_argument("Loai ban doc khong hop le");
}
Loan parseLoan(const std::string &line, const Repository<Reader> &readerRepository, const Repository<Document> &documentRepository) {
    auto fields = split(line);
    if (fields.size() != 6 && fields.size() != 9) {
        throw std::invalid_argument("Phieu muon can 6 hoac 9 truong");
    }
    Reader *reader = readerRepository.find(fields[1]);
    Document *document = documentRepository.find(fields[2]);
    if (!reader || !document) {
        throw std::invalid_argument("Ma ban doc/tai lieu khong ton tai");
    }
    Date borrowedDate = date(fields[3]);
    Date dueDate = date(fields[4]);
    Date returnedDate(1, 1, 2000);
    bool alreadyReturned = fields[5] != "-";
    bool isExpired = false;
    std::string borrowedBranch;
    std::string returnedBranch;
    if (fields.size() == 9) {
        borrowedBranch = fields[6];
        returnedBranch = fields[7];
        isExpired = fields[8] == "1";
    }
    if (alreadyReturned) {
        returnedDate = date(fields[5]);
    }
    return Loan(fields[0], reader, document, borrowedDate, dueDate, borrowedBranch, returnedDate, alreadyReturned, returnedBranch, isExpired);
}
