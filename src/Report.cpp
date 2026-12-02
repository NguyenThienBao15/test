#include "Report.h"
#include "Library.h"
#include "TableFormat.h"

#include <algorithm>
#include <iomanip>
#include <map>
#include <ostream>
#include <sstream>

namespace {

    using TableRows = std::vector<std::vector<std::string>>;
    bool hasColumn(const std::vector<std::size_t> &columns, std::size_t index) {
        return std::find(columns.begin(), columns.end(), index) != columns.end();
    }
    void printTableBorder(std::ostream &out, const std::vector<std::size_t> &widths) {
        out << '+';
        for (std::size_t width : widths) {
            out << std::string(width + 2, '-') << '+';
        }
        out << '\n';
    }
    void printTableRow(std::ostream &out, const std::vector<std::string> &values, const std::vector<std::size_t> &widths, const std::vector<std::size_t> &rightAligned, const std::vector<std::size_t> &highlighted) {
        out << '|';
        for (std::size_t columnIndex = 0; columnIndex < widths.size(); ++columnIndex) {
            const std::string value = tbl::fit(columnIndex < values.size() ? values[columnIndex] : "", widths[columnIndex]);
            const std::size_t padding = widths[columnIndex] - value.size();
            out << ' ';
            if (hasColumn(rightAligned, columnIndex)) {
                out << std::string(padding, ' ');
            }
            if (hasColumn(highlighted, columnIndex) && tbl::colorEnabled(out)) {
                out << "\033[1;33m";
            }
            out << value;
            if (hasColumn(highlighted, columnIndex) && tbl::colorEnabled(out)) {
                out << "\033[0m";
            }
            if (!hasColumn(rightAligned, columnIndex)) {
                out << std::string(padding, ' ');
            }
            out << " |";
        }
        out << '\n';
    }
    void printDataTable(std::ostream &out, const std::string &title, const std::vector<std::string> &headers, const TableRows &rows, const std::vector<std::size_t> &widths, const std::vector<std::size_t> &rightAligned, const std::vector<std::size_t> &highlighted, const std::string &emptyMessage) {
        std::size_t totalWidth = 0;
        for (std::size_t width : widths) {
            totalWidth += width + 2;
        }
        printTableBorder(out, widths);
        out << '|';
        const std::string titleCell = tbl::center(title, totalWidth);
        out << titleCell << "|\n";
        printTableBorder(out, widths);
        printTableRow(out, headers, widths, {}, {});
        printTableBorder(out, widths);
        if (rows.empty()) {
            out << '|' << tbl::center(emptyMessage, totalWidth) << "|\n";
        } else {
            for (const auto &row : rows) {
                printTableRow(out, row, widths, rightAligned, highlighted);
            }
        }
        printTableBorder(out, widths);
    }
} 
Report::Report(Library &lib) : lib(lib) {

}
std::vector<BorrowCount> Report::topBorrowed(std::size_t limit) const {
    std::map<const Document *, int> counts;
    for (const Loan &loan : lib.getLoans()) {
        ++counts[loan.getDocument()];
    }
    std::vector<BorrowCount> rows;
    for (const auto &kv : counts) {
        rows.push_back({kv.first, kv.second});
    }
    std::sort(rows.begin(), rows.end(), [](const BorrowCount &left, const BorrowCount &right) {
        if (left.count != right.count) {
            return left.count > right.count;
        }
        return left.doc->getId() < right.doc->getId();
    });
    if (rows.size() > limit) {
        rows.resize(limit);
    }
    return rows;
}
std::vector<OverdueRow> Report::overdueList(const Date &today) {
    std::vector<OverdueRow> rows;
    for (const Loan *loan : lib.overdue(today)) {
        const int lateDays = loan->daysLate(today);
        rows.push_back({loan, lateDays, loan->getReader()->fineFor(lateDays)});
    }
    std::sort(rows.begin(), rows.end(), [](const OverdueRow &left, const OverdueRow &right) {
        if (left.daysLate != right.daysLate) {
            return left.daysLate > right.daysLate;
        }
        return left.loan->getId() < right.loan->getId();
    });
    return rows;
}
std::array<long, 12> Report::finesByMonth(int year) const {
    std::array<long, 12> total{};
    for (const Loan &loan : lib.getLoans()) {
        if (!loan.isReturned() || loan.isExpired() || loan.getDocument()->isDigital()) {
            continue;
        }
        const Date &returned = loan.getReturned();
        if (returned.getYear() != year) {
            continue;
        }
        total[static_cast<std::size_t>(returned.getMonth() - 1)] += loan.getReader()->fineFor(loan.daysLate(returned));
    }
    return total;
}
std::vector<ReaderLoanCount> Report::activeLoansPerReader() const {
    const auto &loans = lib.getLoans();
    std::vector<ReaderLoanCount> rows;
    for (const Reader *reader : lib.getReaders().filter([](Reader *) { return true; })) {
        const auto active = std::count_if(
            loans.begin(), loans.end(), [reader](const Loan &loan) {
            return loan.getReader() == reader && !loan.isReturned();
        });
        rows.push_back({reader, static_cast<int>(active)});
    }
    return rows;
}
std::vector<EBookStat> Report::ebookStats() const {
    const auto &loans = lib.getLoans();
    std::vector<EBookStat> rows;
    for (const Document *document : lib.getDocuments().filter([](Document *document) { return document->isDigital(); })) {
        auto count = [&](auto pred) {
            return static_cast<int>(std::count_if(loans.begin(), loans.end(), [&](const Loan &loan) {
                return loan.getDocument() == document && pred(loan);
            }));
        };
        rows.push_back(
            {document, document->getMaxConcurrentReaders(), count([](const Loan &) { return true; }),
             count([](const Loan &loan) { return !loan.isReturned(); }),
             count([](const Loan &loan) { return loan.isExpired(); })});
    }
    return rows;
}
std::vector<BranchStat> Report::branchStats() const {
    const auto &loans = lib.getLoans();
    std::vector<BranchStat> rows;
    for (const auto &kv : lib.getBranches()) {
        const Branch &branch = kv.second;
        int titles = 0, copies = 0;
        for (const auto &inventoryEntry : branch.getInventory()) {
            if (inventoryEntry.second > 0) {
                ++titles;
                copies += inventoryEntry.second;
            }
        }
        const auto borrowed = std::count_if(loans.begin(), loans.end(), [&](const Loan &loan) {
            return !loan.getDocument()->isDigital() && loan.getBorrowedBranch() == branch.getId();
        });
        const auto returned = std::count_if(loans.begin(), loans.end(), [&](const Loan &loan) {
            return !loan.getDocument()->isDigital() && loan.isReturned() &&
                   loan.getReturnedBranch() == branch.getId();
        });
        rows.push_back({&branch, titles, copies, static_cast<int>(borrowed), static_cast<int>(returned)});
    }
    return rows;
}
int Report::crossBranchReturns() const {
    const auto &loans = lib.getLoans();
    return static_cast<int>(std::count_if(loans.begin(), loans.end(), [](const Loan &loan) {
        return loan.isReturned() && !loan.isExpired() && !loan.getDocument()->isDigital() && !loan.getReturnedBranch().empty() && loan.getReturnedBranch() != loan.getBorrowedBranch();
    }));
}
void Report::printTopBorrowed(std::ostream &out, std::size_t limit) const {
    tbl::FlagGuard guard(out);
    const auto rows = topBorrowed(limit);
    TableRows data;
    int rank = 0;
    for (const auto &row : rows) {
        data.push_back({std::to_string(++rank), row.doc->getId(), row.doc->getTitle(), row.doc->getKind(), std::to_string(row.count)});
    }
    printDataTable(out, "TOP " + std::to_string(limit) + " TAI LIEU DUOC MUON NHIEU NHAT", {"#", "Ma", "Tieu de", "Loai", "Luot muon"}, data, {3, 8, 34, 10, 10}, {0, 4}, {0, 4}, "(chua co phieu muon nao)");
}
void Report::printOverdue(std::ostream &out, const Date &today) {
    tbl::FlagGuard guard(out);
    const auto rows = overdueList(today);
    TableRows data;
    for (const auto &row : rows) {
        const Loan &loan = *row.loan;
        data.push_back({loan.getId(), loan.getReader()->getId(), loan.getReader()->getName(),
                        loan.getDocument()->getId(), loan.getDocument()->getTitle(),
                        tbl::str(loan.getDue()), std::to_string(row.daysLate), tbl::money(row.fine)});
    }
    printDataTable(out, "PHIEU QUA HAN TAI NGAY " + tbl::str(today), {"Phieu", "Ma BD", "Ten ban doc", "Ma TL", "Tieu de", "Han tra", "Tre", "Phi (d)"}, data, {9, 8, 20, 8, 26, 11, 6, 13}, {6, 7}, {6, 7}, "(khong co phieu qua han)");
    long sum = 0;
    for (const auto &row : rows) {
        sum += row.fine;
    }
    printDataTable(out, "TONG HOP PHIEU QUA HAN", {"So phieu", "Tong phi neu tra hom nay (d)"}, {{std::to_string(rows.size()), tbl::money(sum)}}, {12, 32}, {0, 1}, {0, 1}, "");
}
void Report::printFinesByMonth(std::ostream &out, int year) const {
    tbl::FlagGuard guard(out);
    const auto fines = finesByMonth(year);
    TableRows data;
    long sum = 0;
    for (std::size_t monthIndex = 0; monthIndex < fines.size(); ++monthIndex) {
        data.push_back({std::to_string(monthIndex + 1), tbl::money(fines[monthIndex])});
        sum += fines[monthIndex];
    }
    data.push_back({"Tong", tbl::money(sum)});
    printDataTable(out, "PHI TRE HAN THU DUOC THEO THANG, NAM " + std::to_string(year), {"Thang", "Tong phi (d)"}, data, {8, 16}, {1}, {1}, "");
}
void Report::printActiveLoansPerReader(std::ostream &out) const {
    tbl::FlagGuard guard(out);
    const auto rows = activeLoansPerReader();
    TableRows data;
    for (const auto &row : rows) {
        data.push_back({row.reader->getId(), row.reader->getName(), row.reader->getKind(), std::to_string(row.active), std::to_string(row.reader->getMaxItems())});
    }
    printDataTable(out, "SO TAI LIEU DANG MUON CUA TUNG BAN DOC", {"Ma the", "Ho ten", "Loai", "Dang muon", "Toi da"}, data, {9, 24, 10, 10, 8}, {3, 4}, {3}, "(chua co ban doc)");
}
void Report::printEBookStats(std::ostream &out) const {
    tbl::FlagGuard guard(out);
    const auto rows = ebookStats();
    TableRows data;
    for (const auto &row : rows) {
        const double usage = row.capacity > 0 ? 100.0 * row.active / row.capacity : 0.0;
        std::ostringstream usageText;
        usageText << std::fixed << std::setprecision(1) << usage;
        data.push_back({row.doc->getId(), row.doc->getTitle(), std::to_string(row.capacity),std::to_string(row.active), std::to_string(row.totalLoans), std::to_string(row.expired), usageText.str()});
    }
    printDataTable(out, "THONG KE EBOOK (BIEN THE C)", {"Ma", "Tieu de", "Toi da", "Dang doc", "Tong luot", "Thu hoi", "Su dung %"}, data, {8, 30, 8, 10, 11, 10, 11}, {2, 3, 4, 5, 6}, {3, 6}, "(chua co EBook)");
}
void Report::printBranchStats(std::ostream &out) const {
    tbl::FlagGuard guard(out);
    const auto rows = branchStats();
    TableRows data;
    for (const auto &row : rows) {
        data.push_back({row.branch->getId(), row.branch->getName(), std::to_string(row.titles), std::to_string(row.copies), std::to_string(row.borrowedHere), std::to_string(row.returnedHere)});
    }
    printDataTable(out, "THONG KE CHI NHANH (BIEN THE E)", {"Ma", "Ten chi nhanh", "Dau sach", "Ban ton", "Muon tai", "Tra tai"}, data, {8, 26, 10, 9, 11, 10}, {2, 3, 4, 5}, {2, 3, 4, 5}, "(chua co chi nhanh)");
    printDataTable(out, "LUOT TRA KHAC CHI NHANH MUON", {"Chi so", "Gia tri"}, {{"Phieu tra khac chi nhanh", std::to_string(crossBranchReturns())}}, {30, 12}, {1}, {1}, "");
}
void Report::printInventory(std::ostream &out) const {
    tbl::FlagGuard guard(out);
    TableRows data;
    for (const auto &kv : lib.getBranches()) {
        for (const auto &inv : kv.second.getInventory()) {
            if (inv.second <= 0) {
                continue;
            }
            const Document *document = lib.getDocuments().find(inv.first);
            data.push_back({kv.first, inv.first, document ? document->getTitle() : "?", std::to_string(inv.second)});
        }
    }
    printDataTable(out, "TON KHO THEO CHI NHANH", {"Chi nh.", "Ma TL", "Tieu de", "Ban ton"}, data, {8, 8, 34, 9}, {3}, {3}, "(kho trong)");
}
