#ifndef TILES_H
#define TILES_H

#include "Tile.hpp"

enum Biome {
    OCEAN,
    FOREST,
};

/// @brief Tile owned by players even though no city might be connected to them
class TilePlayer: public Tile {
    private:
        std::shared_ptr<Unit> _unit;
        int8_t _player;
    
    public:
        TilePlayer( int8_t player , 
                    std::shared_ptr<Unit> unit = nullptr) : 
                    _player{player},
                    _unit{unit},
                    Tile{static_cast<ColorEnum>(ColorEnum::COLOR1 + player),{0,0}}
        {}

        ~TilePlayer() = default;

        TT get_type() const override { return TT::PLAYER; };

        UT get_unit_type() const override { return (_unit)?_unit->get_type():UT::EMPTY; };

        void set_unit(std::shared_ptr<Unit> unit) override { _unit = unit; };

        std::shared_ptr<Unit> get_unit() const override { return _unit; };

};

/// @brief Tile which cannot hold units nor be interacted with only deserve decoration purposes
class TileScenery : public Tile {
    private:
        Biome _biome;
        //TODO use something to differentiate forest and ocean
        
    public:
        TileScenery(Biome biome) :
            _biome{biome},
            //TODO change this so it's not necessary to set the index here
            Tile(ColorEnum::EMPTY,{0,0})
        {}
        ~TileScenery() = default;
};

/// @brief Tile unowned by players, bandit can set their camp in these
class TileUnowned : public Tile {
    private:
        std::shared_ptr<Unit> _unit;
    public:
        TileUnowned(std::shared_ptr<Unit> unit = nullptr) :
        _unit{unit},
        // until i know the fucking colorenum i should use
        Tile{ColorEnum::NO_LAND,{0,0}}
        {}
        ~TileUnowned() = default;

        TT get_type() const override { return TT::NPC; };

        void set_unit(std::shared_ptr<Unit> unit) override { _unit = unit; };

        UT get_unit_type() const override { return (_unit)?_unit->get_type():UT::EMPTY; };

        std::shared_ptr<Unit> get_unit() const override { return _unit; };
};


#endif