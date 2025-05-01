#ifndef UNITS_HPP
#define UNITS_HPP

#include <cstdint>
#include <string>
#include <iostream>

#define __UNIT_VILLAGER_COST 10
#define __UNIT_PIKEMEN_COST 20
#define __UNIT_KNIGHT_COST 40 
#define __UNIT_HERO_COST 80
#define __UNIT_TOWER_COST 20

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

inline int8_t name_to_strength(std::string name){
    if(name == "villager")
        return 1;
    if(name == "pikemen")
        return 2;
    if(name == "knight")
        return 3;
    if(name == "hero")
        return 4;
    return 0;
}


/// @brief Parent and abstract class of all units class
class Unit {
    private:
        int8_t _strength;
        bool _visibility = true;

    public:
    Unit(int8_t strength):
        _strength{strength}
    {};
    
    ~Unit() = default;
    
    /// @brief return the unit's strength
    /// @return int8_t strength
    inline int8_t get_strength() const { return _strength; };

    inline void set_strength(int8_t strength) { _strength = strength; };

    /// @brief get the move variable of the specified unit, for all units except subjets if == 0 unit can't move
    /// @return the move value of the unit
    virtual int get_move() const {return 0;};

    /// @brief set the move variable of specified units having one
    /// @param turn value to set the turn variable
    virtual void set_move(int turn) {};

    /// @brief return the type of the unit
    /// @return UT enum type
    virtual UT get_type() const { return UT::ERR; };

    virtual void set_gold(uint16_t golds) {};

    virtual uint16_t get_gold() const { return 0; };

    virtual int16_t get_upkeep() const { return 0; };

    virtual void set_upkeep(int16_t upkeep) {};

    virtual bool is_rebelling() const {return false;};

    virtual void set_rebelling(bool rebelling) {};

    virtual void set_salary(int16_t salary) {};

    virtual uint16_t get_salary() {return 0;};

    virtual int pay_coins(int coins = 1) {return 0;};

    virtual void set_visibility(bool visibility){_visibility = visibility;}

    virtual bool get_visibility() const {return _visibility;}
}; 

/// @brief  Parent Class of units having a maintanance cost
class UnitUpkeep: public Unit {
    private:
        int16_t _upkeep;
        uint16_t _leftToPay;
    
    public:
        UnitUpkeep(
            int8_t strength,
            int16_t upkeep
        ) : _upkeep{upkeep},
            _leftToPay{static_cast<uint16_t>(upkeep)},
            Unit(strength)
        {};
        
        int16_t get_upkeep() const { return _upkeep; };

        void set_upkeep(int16_t upkeep) { _upkeep = upkeep; };

        void set_salary(int16_t salary) override { _leftToPay = salary; };

        int pay_coins(int coins = 1) override { _leftToPay -=coins; return 0;};

        uint16_t get_salary() override { return _leftToPay; };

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

        int pay_coins(int coins = 1) override {           
            if(((int)_vault+coins) < 0){
                int leftToPay = abs(_vault+coins);
                _vault = 0;
                return leftToPay;
            }

            _vault += coins; 
            return 0;
        };
};

/////////////////////////////////////////////////////////////////////////
////////////////////////        NPC UNITS        ////////////////////////
/////////////////////////////////////////////////////////////////////////

/// @brief Bandit
class UnitBandit : public Unit {
    private:
       int _lastMove;

    public:
        UnitBandit() : Unit(0) {};
        ~UnitBandit() = default;

        int get_move() const override { return _lastMove; };

        void set_move(int turn) override { _lastMove = turn; };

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
        bool _rebelling;
        double _lastOffset = 0;
        bool _dirTopOffset = true;

    public:
        UnitSubjects(
            int8_t strength,
            int16_t upkeep
        ):  
            _moveAvailable{false},
            _rebelling{false},
            UnitUpkeep{strength, upkeep}
        {};
        ~UnitSubjects() = default;

        int get_move() const override { return _moveAvailable; }

        void set_move(int boolean) override { _moveAvailable = boolean; }

        UT get_type() const override { return UT::SUBJECTS; }

        int16_t get_anim_pos() const { return _lastOffset; }

        void set_anim_pos(int16_t newOffset) { _lastOffset = newOffset; }

        bool get_anim_dir() const { return _dirTopOffset; }

        void change_anim_dir() { _dirTopOffset = !_dirTopOffset; }
        
        bool is_rebelling() const override {return _rebelling;}

        void set_rebelling(bool rebelling) override { _rebelling = rebelling; }
    
};


#endif