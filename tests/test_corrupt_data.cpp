#include "Library.h"

#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct CerrCapture {
    std::ostringstream buf;
    std::streambuf *old;
    CerrCapture() : old(std::cerr.rdbuf(buf.rdbuf())) {

    }
    ~CerrCapture() {
        std::cerr.rdbuf(old);
    }
};
static bool has(const std::string &text, const std::string &sub) {
    return text.find(sub) != std::string::npos;
}

int main() {
    {
        Library lib;
        std::string log;
        {
            CerrCapture cap;
            assert(lib.load("data_corrupt"));  
            log = cap.buf.str();
        }
        const char *expected[] = {
            "data_corrupt/branches.txt:4:",   // trung ma chi nhanh
            "data_corrupt/documents.txt:3:",  // trung ma tai lieu
            "data_corrupt/documents.txt:4:",  // thieu truong
            "data_corrupt/documents.txt:6:",  // thua truong
            "data_corrupt/documents.txt:7:",  // loai la
            "data_corrupt/documents.txt:8:",  // so sai dinh dang
            "data_corrupt/documents.txt:9:",  // so ban am
            "data_corrupt/documents.txt:12:", // EBook so nguoi doc = 0
            "data_corrupt/readers.txt:3:",    // trung ma the
            "data_corrupt/readers.txt:4:",    // ngay 31/02/2026
            "data_corrupt/readers.txt:5:",    // tien coc khong phai so
            "data_corrupt/readers.txt:6:",    // tien coc am
            "data_corrupt/readers.txt:7:",    // loai la
            "data_corrupt/readers.txt:8:",    // thieu truong
            "data_corrupt/inventory.txt:0:",  // thieu file
            "data_corrupt/loans.txt:3:",      // trung ma phieu
            "data_corrupt/loans.txt:5:",      // so phieu chua tra vuot tong so ban
            "data_corrupt/loans.txt:6:",      // ban doc khong ton tai
            "data_corrupt/loans.txt:7:",      // tai lieu khong ton tai
            "data_corrupt/loans.txt:8:",      // han tra truoc ngay muon
            "data_corrupt/loans.txt:9:",      // ngay 32/10/2026
            "data_corrupt/loans.txt:10:",     // thieu truong
            "data_corrupt/loans.txt:12:",     // ngay tra truoc ngay muon
        };
        for (const char *expectedEntry : expected) {
            assert(has(log, expectedEntry));
        }
        std::size_t lines = 0;
        for (char character : log) {
            if (character == '\n') {
                ++lines;
            }
        }
        assert(lines == sizeof(expected) / sizeof(expected[0])); 
        assert(has(log, "Ngay khong hop le: 31/02/2026"));
        assert(has(log, "vuot ton kho"));
        assert(lib.getDocuments().getSize() == 5); // B001, T001, M001, E002, L001
        assert(lib.getReaders().getSize() == 3);   // SV001, GV003, KH003
        assert(lib.getLoans().size() == 3);        // P0001, P0002, P0009
        assert(lib.getDocuments().find("B001")->getAvailable() == 0); // 2 ban, 2 phieu chua tra
        assert(lib.borrow("KH003", "M001", Date(28, 11, 2026), "BR01").getDue() == Date(5, 12, 2026));
    }
    { 
        Library lib;
        std::string log;
        {
            CerrCapture cap;
            assert(lib.load("khong_co_thu_muc_nay"));
            log = cap.buf.str();
        }
        assert(has(log, "branches.txt:0:") && has(log, "loans.txt:0:"));
        assert(lib.getDocuments().getSize() == 0 && lib.getReaders().getSize() == 0 && lib.getLoans().size() == 0);
    }
    { 
        const auto dir = std::filesystem::temp_directory_path() / "library_bad_inventory_test";
        std::filesystem::remove_all(dir);
        std::filesystem::copy("data", dir, std::filesystem::copy_options::recursive);
        std::ifstream in(dir / "inventory.txt");
        std::stringstream all;
        all << in.rdbuf();
        in.close();
        std::string text = all.str();
        const std::string from = "BR01;B002;0";
        const auto pos = text.find(from);
        assert(pos != std::string::npos);
        text.replace(pos, from.size(), "BR01;B002;10");
        std::ofstream(dir / "inventory.txt") << text;
        Library lib;
        std::string log;
        {
            CerrCapture cap;
            assert(lib.load(dir.string()));
            log = cap.buf.str();
        }
        assert(has(log, "inventory.txt:0:"));
        assert(lib.getDocuments().getSize() == 22);
        std::filesystem::remove_all(dir);
    }
    return 0;
}
