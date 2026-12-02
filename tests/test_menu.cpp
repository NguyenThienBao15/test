// Kiem thu Menu (M6) bang dau vao gia lap. Chay tu thu muc goc cua project (can thu muc data/).
#include "Library.h"
#include "Menu.h"

#include <cassert>
#include <sstream>
#include <string>

static std::string run(Library &lib, const std::string &script, Date *todayOut = nullptr) {
    std::istringstream in(script);
    std::ostringstream out;
    Menu menu(lib, in, out);
    menu.run();
    if (todayOut) {
        *todayOut = menu.getToday();
    }
    return out.str();
}
static bool has(const std::string &text, const std::string &sub) {
    return text.find(sub) != std::string::npos;
}
static std::size_t count(const std::string &text, const std::string &sub) {
    std::size_t total = 0;
    for (std::size_t pos = 0; (pos = text.find(sub, pos)) != std::string::npos; pos += sub.size()) {
        ++total;
    }
    return total;
}

int main() {
    { 
        Library lib;
        Date today;
        std::string out = run(lib, "31/02/2026\nabc\n20/12/2026\n0\n", &today);
        assert(has(out, "Ngay khong hop le"));
        assert(today == Date(20, 12, 2026));
        assert(has(out, "Ngay hien hanh: 20/12/2026"));
    }
    { 
        Library lib;
        run(lib, "");
        run(lib, "20/12/2026\n");
        run(lib, "20/12/2026\n4\nSV001\n");
    }
    {
        Library lib;
        std::string out =
            run(lib,
                "28/11/2026\n"
                "1\n1\ndata\n0\n"         // nap tu data/
                "4\nSV003\nB001\nBR01\n"  // muon -> bi tu choi (SV003 co phieu qua han)
                "6\n"                     // phieu qua han
                "3\n2\nlap trinh\n0\n"    // tim theo tieu de (khong phan biet hoa thuong)
                "3\n3\nnguyen van e\n0\n" // tim theo tac gia (EBook)
                "0\n");
        assert(has(out, "Da nap: 22 tai lieu, 10 ban doc, 30 phieu muon"));
        assert(has(out, "Tu choi:"));
        assert(has(out, "P0015")); 
        assert(has(out, "Lap trinh C++ can ban"));
        assert(has(out, "E001"));
        assert(has(out, "Tam biet."));
    }
    { 
        Library lib;
        std::string out = run(lib,
                              "20/12/2026\n"
                              "8\n3\nBR1\nCo so 1\n0\n" // them chi nhanh
                              "2\n1\n1\nBOOK;X1;Sach moi;2026;2;Tac Gia;NXB\nBR1\n0\n0\n"
                              "2\n2\n1\nGUEST;K9;Khach;31/12/2030;200000\n0\n0\n"
                              "4\nK9\nX1\nBR1\n"              // muon thanh cong
                              "5\nL000001\n21/12/2026\nBR1\n" // tra
                              "2\n1\n2\nX1\n0\n0\n"           // xoa tai lieu
                              "0\n");
        assert(has(out, "Da them chi nhanh."));
        assert(has(out, "Da them tai lieu."));
        assert(has(out, "Da them ban doc."));
        assert(has(out, "Muon thanh cong. Ma phieu: L000001"));
        assert(has(out, "Da tra. So ngay tre:"));
        assert(has(out, "Da xoa."));
        assert(lib.getDocuments().find("X1") == nullptr);
    }
    { 
        Library lib;
        std::string out = run(lib, "20/12/2026\n2\n1\n1\nBOOK;chi;ba\n0\n0\n0\n");
        assert(has(out, "Loi:"));
        assert(has(out, "Tam biet."));
    }
    { 
        Library lib;
        const std::string out = run(lib, "20/12/2026\n7\n1\n3\n0\n0\n");
        assert(count(out, "THONG KE") == 1);
        assert(has(out, "TOP 5 TAI LIEU DUOC MUON NHIEU NHAT"));
        assert(has(out, "SO TAI LIEU DANG MUON CUA TUNG BAN DOC"));
        assert(has(out, "+--------------------------------------------------------+"));
    }
    return 0;
}
