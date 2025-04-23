#ifndef UNITS_H
#define UNITS_H

#include <cstdint>
#include <string>


enum class UnitType {
    EMPTY,
    ERR,
    BANDIT,
    CAMP,
    CITY,
    TOWER,
    SUBJECTS /// if we want a class for each type of warriors we can chaneg this into 4 different types
};

std::string to_string(UnitType unitType);

using UT = UnitType;


/// @brief Parent and abstract class of all units class
class Unit {
    private:
        int8_t _strength;

    public:
    Unit(int8_t strength):
        _strength{strength}
    {};
    
    ~Unit() = default;
    
    /// @brief return the unit's strength
    /// @return int8_t strength
    inline int8_t get_strength() const { return _strength; };

    inline void set_strength(int8_t strength) { _strength = strength; };

    virtual bool can_move() const {return false;};

    /// @brief restore the unit's move
    virtual void enable_move() {};

    /// @brief use the unit's move
    virtual void disable_move() {};

    /// @brief return the type of the unit
    /// @return UT enum type
    virtual UT get_type() const { return UT::ERR; };

    virtual void set_gold(uint16_t golds) {};

    virtual uint16_t get_gold() const { return 0; };

    virtual int16_t get_upkeep() const { return 0; };

    virtual void set_upkeep(int16_t upkeep) {};

}; 

/// @brief  Parent Class of units having a maintanance cost
class UnitUpkeep: public Unit {
    private:
        int16_t _upkeep;
    
    public:
        UnitUpkeep(
            int8_t strength,
            int16_t upkeep
        ) : _upkeep{upkeep},
            Unit(strength)
        {};
        
        int16_t get_upkeep() const { return _upkeep; };

        void set_upkeep(int16_t upkeep) { _upkeep = upkeep; };

};

/// @brief Parent Class of units having a stock of gold
class UnitVault : public Unit {
    private:
    uint16_t _vault;

    public:
        UnitVault(uint16_t vault) : _vault{vault} , Unit(1) {};
        ~UnitVault() = default;

        void set_gold(uint16_t golds) override  { _vault = golds; };

        uint16_t get_gold() const override { return _vault; };
};

/////////////////////////////////////////////////////////////////////////
////////////////////////        NPC UNITS        ////////////////////////
/////////////////////////////////////////////////////////////////////////

/// @brief Bandit
class UnitBandit : public Unit {
    private:
        bool _alreadyMoved;

    public:
        UnitBandit() : Unit(0) {};
        ~UnitBandit() = default;

        bool can_move() const override { return _alreadyMoved; };

        void enable_move() override { _alreadyMoved = true; };

        void disable_move() override { _alreadyMoved = false; };

        UT get_type() const override  { return UT::BANDIT; };
};


/// @brief Bandit Camp
class UnitCamp : public UnitVault {
    public:
        UnitCamp(uint16_t vault) : UnitVault(vault) {};
        ~UnitCamp() = default;

        UT get_type() const override { return UT::CAMP; };
};


/////////////////////////////////////////////////////////////////////////
////////////////////////       PLAYER UNITS      ////////////////////////
/////////////////////////////////////////////////////////////////////////

/// @brief city with having a stock o gold
class UnitCity : public UnitVault {
    public:
        UnitCity(uint16_t vault) : UnitVault(vault) {};
        ~UnitCity() = default;

        UT get_type() const override { return UT::CITY; };
};

/// @brief Tower protecting adjacent tiles
class UnitTower : public UnitUpkeep {
    public:
        UnitTower() : UnitUpkeep(2,2) {};
        ~UnitTower() = default;

        UT get_type() const override { return UT::TOWER; };
};

/// @brief all units subject to a player : peasant pikeman knigh and hero
class UnitSubjects : public UnitUpkeep {
    private:
        bool _moveAvailable;

    public:
        UnitSubjects(
            int8_t strength,
            int16_t upkeep
        ):  
            _moveAvailable{false},
            UnitUpkeep{strength,upkeep}
        {};
        ~UnitSubjects() = default;

        bool can_move() const override { return _moveAvailable; };

        /// @brief restore the unit's move
        void enable_move() override { _moveAvailable = true; };

        /// @brief use the unit's move
        void disable_move() override { _moveAvailable = false; };

        UT get_type() const override { return UT::SUBJECTS; };

};


#endif