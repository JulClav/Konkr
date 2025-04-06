#ifndef UNIT_H
#define UNIT_H

#include <cstdint>

class Unit {
    private:
        int8_t _strength;
        bool _moovable;

    public:
        /// @enum UnitEnum
        /// @brief represent units which can wander the tiles
        enum UnitEnum {
            U_EMPTY = 'E',
            U_PEASANT = 'F',
            U_PIKEMAN = 'P',
            U_KNIGHT = 'K',
            U_HERO = 'H',
            U_CITY = 'C',
            U_TOWER = 'T',
            U_BANDIT = 'B'
        };

        /// @brief turn a char into string correspondign to TileEnum debug only
        /// @param tile a char correspondign to a TileEnum type
        /// @return a strong indicating tile nature
        static inline const char* UnitEnumToString(char unit) {
            switch (unit) {
                case U_EMPTY:    return "Empty";
                case U_PEASANT:  return "Peasant";
                case U_PIKEMAN:  return "Pikeman";
                case U_KNIGHT:   return "Knight";
                case U_HERO:     return "Hero";
                case U_CITY:     return "City";
                case U_TOWER:    return "Tower";
                case U_BANDIT:   return "Bandit";
                default:         return "Unknown Unit";
            }
        }
}; 

#endif