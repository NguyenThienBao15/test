#pragma once

#include <iosfwd>
#include <string>

class Document {
public:
    Document(const std::string &id, const std::string &title, int year, int totalCopies);
    virtual ~Document() = default;
    const std::string &getId() const noexcept {
        return id;
    }
    const std::string &getTitle() const noexcept {
        return title;
    }
    int getYear() const noexcept {
        return year;
    }
    int getTotalCopies() const noexcept {
        return totalCopies;
    }
    int getAvailable() const noexcept {
        return available;
    }
    void setAvailable(int availableCopies);
    virtual int getLoanDays() const = 0;
    virtual std::string getKind() const = 0;
    virtual void save(std::ostream &out) const = 0;
    virtual void print(std::ostream &out) const;
    virtual std::string getAuthor() const {
        return {};
    }
    virtual bool isDigital() const noexcept {
        return false;
    }
    virtual int getMaxConcurrentReaders() const noexcept {
        return 0;
    }
    bool canTakeHome() const noexcept {
        return isDigital() || getLoanDays() > 0;
    }

protected:
    std::string id, title;
    int year, totalCopies, available;
};
std::ostream &operator<<(std::ostream &out, const Document &doc);
