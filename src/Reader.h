#pragma once

#include "Date.h"
#include "FinePolicy.h"

#include <iosfwd>
#include <string>

class Reader {
public:
    virtual ~Reader() = default;
    const std::string &getId() const noexcept {
        return id;
    }
    const std::string &getName() const noexcept {
        return name;
    }
    const Date &getExpiry() const noexcept {
        return expiry;
    }
    const FinePolicy *getPolicy() const noexcept {
        return policy;
    }
    void setPolicy(const FinePolicy *);
    bool isExpired(const Date &date) const {
        return expiry < date;
    }
    virtual bool canBorrow(const Date &date) const {
        return !isExpired(date);
    }
    long fineFor(int lateDays) const {
        return policy->fine(lateDays);
    }
    virtual int getMaxItems() const = 0;
    virtual int getLoanFactor() const {
        return 1;
    }
    virtual std::string getKind() const = 0;
    virtual void save(std::ostream &) const = 0;
    virtual void print(std::ostream &) const;

protected:
    Reader(const std::string &, const std::string &, const Date &, const FinePolicy *);

private:
    std::string id, name;
    Date expiry;
    const FinePolicy *policy;
};
std::ostream &operator<<(std::ostream &, const Reader &);
