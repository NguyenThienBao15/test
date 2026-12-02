#include "FinePolicy.h"

#include <stdexcept>

long PerDayFine::fine(int lateDays) const {
    if (lateDays < 0) {
        throw std::invalid_argument("So ngay tre am");
    }
    return 2000L * lateDays;
}
long NoFine::fine(int lateDays) const {
    if (lateDays < 0) {
        throw std::invalid_argument("So ngay tre am");
    }
    return 0;
}
long ProgressiveFine::fine(int lateDays) const {
    if (lateDays < 0) {
        throw std::invalid_argument("So ngay tre am");
    }
    return 1000L * (lateDays < 7 ? lateDays : 7) + 3000L * (lateDays > 7 ? lateDays - 7 : 0);
}
