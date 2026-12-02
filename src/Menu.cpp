#include "Menu.h"
#include "FactoryFunctions.h"
#include "Library.h"
#include "TableFormat.h"

#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>

namespace {
    void printDocuments(std::ostream &out, const std::vector<Document *> &docs) {
        tbl::FlagGuard guard(out);
        if (docs.empty()) {
            out << "(khong co tai lieu)\n";
            return;
        }
        out << std::left << std::setw(8) << "Ma" << std::setw(11) << "Loai" << std::setw(30) << "Tieu de" << std::setw(18) << "Tac gia" << std::right << std::setw(6) << "Nam" << std::setw(6) << "Tong*" << std::setw(6) << "Con" << '\n' << tbl::rule(85) << '\n';
        for (const Document *document : docs) {
            const int total = document->isDigital() ? document->getMaxConcurrentReaders() : document->getTotalCopies();
            out << std::left << std::setw(8) << tbl::fit(document->getId(), 7) << std::setw(11) << document->getKind() << std::setw(30) << tbl::fit(document->getTitle(), 29) << std::setw(18) << tbl::fit(document->getAuthor(), 17) << std::right << std::setw(6) << document->getYear() << std::setw(6) << total << std::setw(6) << document->getAvailable() << '\n';
        }
        out << "(*) EBook: so nguoi doc dong thoi toi da\n";
    }
    void printReaders(std::ostream &out, const std::vector<Reader *> &readers) {
        tbl::FlagGuard guard(out);
        if (readers.empty()) {
            out << "(khong co ban doc)\n";
            return;
        }
        out << std::left << std::setw(9) << "Ma the" << std::setw(10) << "Loai" << std::setw(24) << "Ho ten" << std::setw(12) << "Het han" << std::setw(12) << "Phat" << '\n' << tbl::rule(67) << '\n';
        for (const Reader *reader : readers) {
            out << std::left << std::setw(9) << tbl::fit(reader->getId(), 8) << std::setw(10) << reader->getKind() << std::setw(24) << tbl::fit(reader->getName(), 23) << std::setw(12) << tbl::str(reader->getExpiry()) << std::setw(12) << reader->getPolicy()->getName() << '\n';
        }
    }
} 
Menu::Menu(Library &lib, std::istream &in, std::ostream &out) : lib(lib), report(lib), in(in), out(out) {

}
bool Menu::readLine(const std::string &prompt, std::string &value) {
    out << prompt << std::flush;
    if (!std::getline(in, value)) {
        eof = true;
        value.clear();
        return false;
    }
    value = tbl::trim(value);
    return true;
}
bool Menu::readDate(const std::string &prompt, Date &dateValue) {
    for (;;) {
        std::string dateText;
        if (!readLine(prompt, dateText)) {
            return false;
        }
        std::istringstream input(dateText);
        Date parsedDate;
        char extra;
        if ((input >> parsedDate) && !(input >> extra)) {
            dateValue = parsedDate;
            return true;
        }
        out << "Ngay khong hop le (can dang dd/mm/yyyy, ngay phai ton tai). Nhap lai.\n";
    }
}
bool Menu::readInt(const std::string &prompt, int &numberValue) {
    std::string inputText;
    if (!readLine(prompt, inputText)) {
        return false;
    }
    try {
        std::size_t parsedLength = 0;
        const int parsedNumber = std::stoi(inputText, &parsedLength);
        if (parsedLength != inputText.size()) {
            throw std::invalid_argument("x");
        }
        numberValue = parsedNumber;
        return true;
    } catch (const std::exception &) {
        out << "So khong hop le.\n";
        return false;
    }
}
std::string Menu::askChoice(const std::vector<std::string> &lines) {
    out << '\n';
    if (lines.empty()) {
        out << "Khong co lua chon.\n";
    } else {
        std::string title = tbl::trim(lines.front());
        while (!title.empty() && title.front() == '-') {
            title.erase(title.begin());
        }
        while (!title.empty() && title.back() == '-') {
            title.pop_back();
        }
        title = tbl::trim(title);
        std::vector<std::string> choices;
        for (std::size_t lineIndex = 1; lineIndex < lines.size(); ++lineIndex) {
            choices.push_back(lines[lineIndex]);
        }
        tbl::printMenu(out, title, choices);
    }
    std::string choice;
    readLine("Chon chuc nang: ", choice);
    return choice;
}
void Menu::showMainMenu() {
    tbl::printMenu(out, "QUAN LY THU VIEN", {"Ngay hien hanh: " + tbl::str(today), "1. Nap / luu du lieu", "2. Tai lieu va ban doc (them, xoa, xem)", "3. Tim tai lieu", "4. Muon", "5. Tra", "6. Phieu qua han", "7. Thong ke", "8. Chi nhanh (ton kho, chuyen ban)", "9. Doi ngay hien hanh", "0. Thoat"}, 60);
}
void Menu::run() {
    if (!readDate("Nhap ngay hien hanh (dd/mm/yyyy): ", today)) {
        return;
    }
    while (!eof) {
        showMainMenu();
        std::string choice;
        if (!readLine("Chon chuc nang: ", choice)) {
            break;
        }
        if (choice == "0") {
            break;
        }
        try {
            if (choice == "1") {
                dataMenu();
            } else if (choice == "2") {
                catalogMenu();
            } else if (choice == "3") {
                searchMenu();
            } else if (choice == "4") {
                borrow();
            } else if (choice == "5") {
                giveBack();
            } else if (choice == "6") {
                overdue();
            } else if (choice == "7") {
                statsMenu();
            } else if (choice == "8") {
                branchMenu();
            } else if (choice == "9") {
                changeDate();
            } else {
                out << "Lua chon khong hop le.\n";
            }
        } catch (const std::exception &exception) {
            out << "Loi: " << exception.what() << '\n';
        }
    }
    out << "Tam biet.\n";
}
void Menu::dataMenu() {
    for (;;) {
        const std::string choice =
            askChoice({"-- DU LIEU --", "1. Nap tu thu muc (thay the du lieu hien tai)", "2. Luu ra thu muc", "0. Quay lai"});
        if (eof || choice == "0") {
            return;
        }
        if (choice != "1" && choice != "2") {
            out << "Lua chon khong hop le.\n";
            continue;
        }
        std::string dir;
        if (!readLine("Thu muc (Enter = data): ", dir)) {
            return;
        }
        if (dir.empty()) {
            dir = "data";
        }
        if (choice == "1") {
            lib.load(dir); 
            out << "Da nap: " << lib.getDocuments().getSize() << " tai lieu, " << lib.getReaders().getSize() << " ban doc, " << lib.getLoans().size() << " phieu muon. (Loi dong hong, neu co, in ra cerr)\n";
        } else if (lib.save(dir)) {
            out << "Da luu vao thu muc '" << dir << "'.\n";
        } else {
            out << "Khong ghi duoc vao '" << dir << "' (thu muc co ton tai khong?).\n";
        }
    }
}
void Menu::catalogMenu() {
    for (;;) {
        const std::string choice =
            askChoice({"-- TAI LIEU VA BAN DOC --", "1. Tai lieu", "2. Ban doc", "0. Quay lai"});
        if (eof || choice == "0") {
            return;
        }
        try {
            if (choice == "1") {
                documentMenu();
            } else if (choice == "2") {
                readerMenu();
            } else {
                out << "Lua chon khong hop le.\n";
            }
        } catch (const std::exception &exception) {
            out << "Loi: " << exception.what() << '\n';
        }
    }
}
void Menu::documentMenu() {
    for (;;) {
        const std::string choice =
            askChoice({"-- TAI LIEU --", "1. Them", "2. Xoa", "3. Xem tat ca", "0. Quay lai"});
        if (eof || choice == "0") {
            return;
        }
        try {
            if (choice == "1") {
                out << "Nhap 1 dong theo dinh dang file documents.txt, vi du:\n" << "  BOOK;ma;tieu de;nam;so ban;tac gia;nxb\n" << "  TEXTBOOK;ma;tieu de;nam;so ban;tac gia;nxb;ma hoc phan\n" << "  REFERENCE;ma;tieu de;nam;so ban;tac gia;nxb\n" << "  MAGAZINE;ma;tieu de;nam;so ban;so phat hanh;thang\n" << "  THESIS;ma;tieu de;nam;so ban;tac gia;nguoi huong dan\n" << "  EBOOK;ma;tieu de;nam;tac gia;so nguoi doc dong thoi;so ngay doc\n";
                std::string line;
                if (!readLine("> ", line)) {
                    return;
                }
                std::unique_ptr<Document> doc(parseDocument(line));
                std::string branch;
                if (!doc->isDigital() && !readLine("Chi nhanh nhap kho: ", branch)) {
                    return;
                }
                if (lib.addDocument(doc.get(), branch)) {
                    doc.release();
                    out << "Da them tai lieu.\n";
                } else {
                    out << "Khong them duoc (trung ma, hoac chi nhanh khong ton tai).\n";
                }
            } else if (choice == "2") {
                std::string id;
                if (!readLine("Ma tai lieu can xoa: ", id)) {
                    return;
                }
                if (!lib.getDocuments().find(id)) {
                    out << "Khong tim thay tai lieu.\n";
                } else if (lib.removeDocument(id)) {
                    out << "Da xoa.\n";
                } else {
                    out << "Khong xoa duoc: tai lieu dang co nguoi muon.\n";
                }
            } else if (choice == "3") {
                printDocuments(out, lib.getDocuments().filter([](Document *) { return true; }));
            } else {
                out << "Lua chon khong hop le.\n";
            }
        } catch (const std::exception &exception) {
            out << "Loi: " << exception.what() << '\n';
        }
    }
}
void Menu::readerMenu() {
    for (;;) {
        const std::string choice = askChoice({"-- BAN DOC --", "1. Them", "2. Xoa", "3. Xem tat ca", "0. Quay lai"});
        if (eof || choice == "0") {
            return;
        }
        try {
            if (choice == "1") {
                out << "Nhap 1 dong theo dinh dang file readers.txt, vi du:\n" << "  STUDENT;ma the;ho ten;dd/mm/yyyy;khoa\n" << "  LECTURER;ma the;ho ten;dd/mm/yyyy;bo mon\n" << "  GUEST;ma the;ho ten;dd/mm/yyyy;tien dat coc\n";
                std::string line;
                if (!readLine("> ", line)) {
                    return;
                }
                const FinePolicy *policies[3] = {lib.getPerDayPolicy(), lib.getNoFinePolicy(), lib.getProgressivePolicy()};
                std::unique_ptr<Reader> reader(parseReader(line, policies));
                if (lib.addReader(reader.get())) {
                    reader.release();
                    out << "Da them ban doc.\n";
                } else {
                    out << "Khong them duoc (trung ma the).\n";
                }
            } else if (choice == "2") {
                std::string id;
                if (!readLine("Ma the can xoa: ", id)) {
                    return;
                }
                if (!lib.getReaders().find(id)) {
                    out << "Khong tim thay ban doc.\n";
                } else if (lib.removeReader(id)) {
                    out << "Da xoa.\n";
                } else {
                    out << "Khong xoa duoc: ban doc dang giu tai lieu.\n";
                }
            } else if (choice == "3") {
                printReaders(out, lib.getReaders().filter([](Reader *) { return true; }));
            } else {
                out << "Lua chon khong hop le.\n";
            }
        } catch (const std::exception &exception) {
            out << "Loi: " << exception.what() << '\n';
        }
    }
}
void Menu::searchMenu() {
    for (;;) {
        const std::string choice =
            askChoice({"-- TIM TAI LIEU --", "1. Theo ma", "2. Theo mot phan tieu de", "3. Theo tac gia", "0. Quay lai"});
        if (eof || choice == "0") {
            return;
        }
        if (choice != "1" && choice != "2" && choice != "3") {
            out << "Lua chon khong hop le.\n";
            continue;
        }
        std::string searchTerm;
        if (!readLine("Nhap tu khoa: ", searchTerm)) {
            return;
        }
        if (searchTerm.empty()) {
            out << "Tu khoa rong.\n";
            continue;
        }
        const std::string key = tbl::lower(searchTerm);
        std::vector<Document *> hits;
        if (choice == "1") {
            if (Document *document = lib.getDocuments().find(searchTerm)) {
                hits.push_back(document);
            }
        } else if (choice == "2") {
            hits = lib.getDocuments().filter([&key](Document *document) {
                return tbl::lower(document->getTitle()).find(key) != std::string::npos;
            });
        } else {
            hits = lib.getDocuments().filter([&key](Document *document) {
                return tbl::lower(document->getAuthor()).find(key) != std::string::npos;
            });
        }
        printDocuments(out, hits);
    }
}
void Menu::borrow() {
    std::string readerId, docId, branch;
    if (!readLine("Ma ban doc: ", readerId) || !readLine("Ma tai lieu: ", docId)) {
        return;
    }
    const Document *doc = lib.getDocuments().find(docId);
    if (doc && !doc->isDigital() && !readLine("Chi nhanh muon: ", branch)) {
        return;
    }
    try {
        const Loan &loan = lib.borrow(readerId, docId, today, branch);
        out << "Muon thanh cong. Ma phieu: " << loan.getId() << ", han tra: " << loan.getDue() << '\n';
    } catch (const std::exception &exception) {
        out << "Tu choi: " << exception.what() << '\n';
    }
}
void Menu::giveBack() {
    std::string loanId;
    if (!readLine("Ma phieu: ", loanId)) {
        return;
    }
    const Loan *loan = lib.findLoan(loanId);
    if (!loan) {
        out << "Khong tim thay phieu muon.\n";
        return;
    }
    if (loan->isReturned()) {
        out << "Phieu nay da dong.\n";
        return;
    }
    Date returned;
    if (!readDate("Ngay tra (dd/mm/yyyy): ", returned)) {
        return;
    }
    std::string branch;
    if (!loan->getDocument()->isDigital() && !readLine("Chi nhanh tra: ", branch)) {
        return;
    }
    try {
        const int late = loan->daysLate(returned);
        const long fee = lib.giveBack(loanId, returned, branch);
        out << "Da tra. So ngay tre: " << late << ", phi: " << tbl::money(fee) << " d\n";
    } catch (const std::exception &exception) {
        out << "Khong tra duoc: " << exception.what() << '\n';
    }
}
void Menu::overdue() {
    report.printOverdue(out, today);
}
void Menu::statsMenu() {
    const std::vector<std::string> menu = {"-- THONG KE --", "1. Top 5 tai lieu duoc muon nhieu nhat", "2. Tong phi thu duoc theo thang cua mot nam", "3. So tai lieu dang muon cua tung ban doc", "4. EBook (bien the C)", "5. Chi nhanh (bien the E)", "0. Quay lai"};
    std::string choice = askChoice(menu);
    while (!eof && choice != "0") {
        if (choice == "1") {
            report.printTopBorrowed(out, 5);
        } else if (choice == "2") {
            int year = 0;
            if (readInt("Nam (vi du 2026): ", year)) {
                report.printFinesByMonth(out, year);
            }
        } else if (choice == "3") {
            report.printActiveLoansPerReader(out);
        } else if (choice == "4") {
            report.printEBookStats(out);
        } else if (choice == "5") {
            report.printBranchStats(out);
        } else {
            out << "Lua chon khong hop le.\n";
        }
        if (eof || !readLine("Chon thong ke (0 = quay lai): ", choice)) {
            return;
        }
    }
}
void Menu::branchMenu() {
    for (;;) {
        const std::string choice = askChoice({"-- CHI NHANH --", "1. Xem ton kho", "2. Chuyen ban giua hai chi nhanh", "3. Them chi nhanh", "0. Quay lai"});
        if (eof || choice == "0") {
            return;
        }
        try {
            if (choice == "1") {
                report.printBranchStats(out);
                report.printInventory(out);
            } else if (choice == "2") {
                std::string docId, from, to;
                int qty = 0;
                if (!readLine("Ma tai lieu: ", docId) || !readLine("Tu chi nhanh: ", from) || !readLine("Den chi nhanh: ", to)) {
                    return;
                }
                if (!readInt("So ban chuyen: ", qty)) {
                    continue;
                }
                lib.transferCopies(docId, from, to, qty);
                out << "Da chuyen " << qty << " ban cua " << docId << " tu " << from << " sang " << to << ".\n";
            } else if (choice == "3") {
                std::string id, name;
                if (!readLine("Ma chi nhanh moi: ", id) || !readLine("Ten chi nhanh: ", name)) {
                    return;
                }
                out << (lib.addBranch(id, name) ? "Da them chi nhanh.\n" : "Khong them duoc (trung ma).\n");
            } else {
                out << "Lua chon khong hop le.\n";
            }
        } catch (const std::exception &exception) {
            out << "Loi: " << exception.what() << '\n';
        }
    }
}
void Menu::changeDate() {
    Date newDate;
    if (readDate("Ngay hien hanh moi (dd/mm/yyyy): ", newDate)) {
        today = newDate;
        out << "Ngay hien hanh: " << today << '\n';
    }
}
