#include "Branch.h"

#include <stdexcept>

Branch::Branch(const std::string &branchId, const std::string &branchName) : id(branchId), name(branchName) {
    if (branchId.empty() || branchName.empty()) {
        throw std::invalid_argument("Chi nhanh khong hop le");
    }
}
int Branch::getAvailable(const std::string &documentId) const {
    auto it = inventory.find(documentId);
    return it == inventory.end() ? 0 : it->second;
}
void Branch::setAvailable(const std::string &documentId, int availableCount) {
    if (documentId.empty() || availableCount < 0) {
        throw std::invalid_argument("Ton kho chi nhanh khong hop le");
    }
    inventory[documentId] = availableCount;
}
void Branch::changeAvailable(const std::string &documentId, int delta) {
    int nextAvailable = getAvailable(documentId) + delta;
    if (nextAvailable < 0) {
        throw std::runtime_error("Chi nhanh khong du ban kha dung");
    }
    inventory[documentId] = nextAvailable;
}
