#include "Loan.h"
#include "Document.h"
#include "Reader.h"

#include <ostream>
#include <stdexcept>

Loan::Loan(const std::string &loanId, Reader *readerPtr, Document *documentPtr, const Date &borrowedDate, const Date &dueDate, const std::string &borrowedBranchId, const Date &returnedDate, bool alreadyReturned, const std::string &returnedBranchId, bool isExpired) : id(loanId), reader(readerPtr), document(documentPtr), borrowed(borrowedDate), due(dueDate), returned(returnedDate), borrowedBranch(borrowedBranchId), returnedBranch(returnedBranchId), returnedFlag(alreadyReturned), expired(isExpired) {
    if (loanId.empty() || !readerPtr || !documentPtr || dueDate < borrowedDate || (alreadyReturned && returnedDate < borrowedDate)) {
        throw std::invalid_argument("Phieu muon khong hop le");
    }
    if (documentPtr->isDigital() && !borrowedBranchId.empty()) {
        throw std::invalid_argument("EBook khong gan chi nhanh");
    }
}
void Loan::close(const Date &returnedDate, const std::string &branchId) {
    if (returnedFlag || returnedDate < borrowed) {
        throw std::invalid_argument("Ngay tra khong hop le");
    }
    returned = returnedDate;
    returnedFlag = true;
    returnedBranch = branchId;
}
void Loan::expire() {
    if (!returnedFlag && document->isDigital()) {
        returned = due;
        returnedFlag = true;
        expired = true;
    }
}
int Loan::daysLate(const Date &returnedDate) const {
    if (document->isDigital() || expired) {
        return 0;
    }
    int lateDays = returnedDate - due;
    return lateDays > 0 ? lateDays : 0;
}
bool Loan::isOverdue(const Date &today) const {
    return !returnedFlag && !document->isDigital() && due < today;
}
std::ostream &operator<<(std::ostream &out, const Loan &loan) {
    out << loan.getId() << " | " << loan.getReader()->getId() << " | " << loan.getDocument()->getId() << " | " << loan.getBorrowed() << " | " << loan.getDue() << " | ";
    if (loan.isExpired()) {
        out << "EXPIRED";
    } else if (loan.isReturned()) {
        out << loan.getReturned();
    } else {
        out << "-";
    }
    return out;
}
