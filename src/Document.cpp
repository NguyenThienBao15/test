#include "Document.h"

#include <ostream>
#include <stdexcept>

Document::Document(const std::string &id, const std::string &title, int year, int total) : id(id), title(title), year(year), totalCopies(total), available(total) {
    if (id.empty() || title.empty() || year < 0 || total < 0) {
        throw std::invalid_argument("Thong tin tai lieu khong hop le");
    }
}
void Document::setAvailable(int availableCount) {
    if (availableCount < 0 || availableCount > (isDigital() ? getMaxConcurrentReaders() : totalCopies)) {
        throw std::invalid_argument("So ban kha dung khong hop le");
    }
    available = availableCount;
}
void Document::print(std::ostream &out) const {
    out << "Ma: " << id << " | Ten: " << title << " | Nam: " << year << " | Tong ban: " << totalCopies << " | Kha dung: " << available;
}
std::ostream &operator<<(std::ostream &out, const Document &document) {
    document.print(out);
    return out;
}
