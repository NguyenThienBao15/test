#pragma once

#include <cstddef>
#include <map>
#include <string>
#include <vector>

template <class T> 
class Repository {
public:
    Repository() = default;
    Repository(const Repository &) = delete;
    Repository &operator=(const Repository &) = delete;
    ~Repository() {
        clear();
    }
    bool add(T *item) {
        if (!item || item->getId().empty() || items.count(item->getId())) {
            return false;
        }
        items.emplace(item->getId(), item);
        return true;
    }
    T *find(const std::string &id) const {
        auto itemPosition = items.find(id);
        return itemPosition == items.end() ? nullptr : itemPosition->second;
    }
    bool remove(const std::string &id) {
        auto itemPosition = items.find(id);
        if (itemPosition == items.end()) {
            return false;
        }
        delete itemPosition->second;
        items.erase(itemPosition);
        return true;
    }
    std::size_t getSize() const noexcept {
        return items.size();
    }
    template <class Predicate> std::vector<T *> filter(Predicate predicate) const {
        std::vector<T *> matchingItems;
        for (auto &entry : items) {
            if (predicate(entry.second)) {
                matchingItems.push_back(entry.second);
            }
        }
        return matchingItems;
    }
    void clear() noexcept {
        for (auto &entry : items) {
            delete entry.second;
        }
        items.clear();
    }

private:
    std::map<std::string, T *> items;
};
