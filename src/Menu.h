#pragma once

#include "Date.h"
#include "Report.h"

#include <iosfwd>
#include <string>
#include <vector>

class Library;
class Menu {
public:
    Menu(Library &lib, std::istream &in, std::ostream &out);
    void run();
    const Date &getToday() const noexcept {
        return today;
    }

private:
    Library &lib;
    Report report;
    std::istream &in;
    std::ostream &out;
    Date today;
    bool eof = false;
    bool readLine(const std::string &prompt, std::string &value);
    bool readDate(const std::string &prompt, Date &dateValue);
    bool readInt(const std::string &prompt, int &numberValue);
    std::string askChoice(const std::vector<std::string> &lines);
    void showMainMenu();
    void dataMenu();
    void catalogMenu();
    void documentMenu();
    void readerMenu();
    void searchMenu();
    void borrow();
    void giveBack();
    void overdue();
    void statsMenu();
    void branchMenu();
    void changeDate();
};
