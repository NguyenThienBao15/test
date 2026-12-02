#pragma once

#include <map>
#include <string>

class Branch {
public:
    Branch(const std::string &id, const std::string &name);
    const std::string &getId() const noexcept {
        return id;
    }
    const std::string &getName() const noexcept {
        return name;
    }
    int getAvailable(const std::string &docId) const;
    void setAvailable(const std::string &docId, int count);
    void changeAvailable(const std::string &docId, int delta);
    const std::map<std::string, int> &getInventory() const noexcept {
        return inventory;
    }

private:
    std::string id, name;
    std::map<std::string, int> inventory;
};
