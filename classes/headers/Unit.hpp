#ifndef UNIT_H
#define UNIT_H

#include <cstdint>

class Unit {
    private:
        int8_t _strength;
        int8_t _upkeep;

    public:
    
    inline int8_t getStregth() const {return _strength;}
        
}; 
#endif