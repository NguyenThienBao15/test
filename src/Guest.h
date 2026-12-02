#pragma once

#include "Reader.h"

class Guest : public Reader {
public:
    Guest(const std::string &, const std::string &, const Date &, long, const FinePolicy *);
    long getDeposit() const noexcept {
        return deposit;
    }
    bool hasEnoughDeposit() const noexcept {
        return deposit >= 100000L;
    }
    bool canBorrow(const Date &date) const override {
        return Reader::canBorrow(date) && hasEnoughDeposit();
    }
    int getMaxItems() const override {
        return 2;
    }
    std::string getKind() const override {
        return "GUEST";
    }
    void save(std::ostream &) const override;
    void print(std::ostream &) const override;

private:
    long deposit;
};
