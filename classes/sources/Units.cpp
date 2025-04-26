#include "Units.hpp"

#ifdef DEBUG
std::string to_string(UnitType unitType) {
    switch (unitType) {
        case UnitType::EMPTY: return "EMPTY";
        case UnitType::ERR: return "ERR";
        case UnitType::BANDIT: return "BANDIT";
        case UnitType::CAMP: return "CAMP";
        case UnitType::CITY: return "CITY";
        case UnitType::TOWER: return "TOWER";
        case UnitType::SUBJECTS: return "SUBJECTS";
        default: return "UNKNOWN";
    }
}
#endif