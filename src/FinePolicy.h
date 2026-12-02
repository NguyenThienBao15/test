#pragma once

#include <string>

class FinePolicy {
public:
    virtual ~FinePolicy() = default;
    virtual long fine(int daysLate) const = 0;
    virtual std::string getName() const = 0;
};
class PerDayFine : public FinePolicy {
public:
    long fine(int) const override;
    std::string getName() const override {
        return "Theo ngay";
    }
};
class NoFine : public FinePolicy {
public:
    long fine(int) const override;
    std::string getName() const override {
        return "Mien phat";
    }
};
class ProgressiveFine : public FinePolicy {
public:
    long fine(int) const override;
    std::string getName() const override {
        return "Luy tien";
    }
};
