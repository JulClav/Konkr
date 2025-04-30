#ifndef TILES_H
#define TILES_H

#include "Tile.hpp"

enum Biome {
    OCEAN,
    FOREST,
};

using shrUnit = std::shared_ptr<Unit>;

class TileUnit: public Tile {
    private:
    std::shared_ptr<Unit> _unit;


    public:
        TileUnit(   ColorEnum color,
                    std::shared_ptr<Unit> unit = nullptr,
                    i16Point index = {0,0}) : 
                    _unit{unit},
                    Tile{color,index}
        {}

        TileUnit(const shrTile& tileUnit);

        ~TileUnit() = default;

        TT get_type() const override { return TT::PLAYER; };

        UT get_unit_type() const override { return (_unit)?_unit->get_type():UT::EMPTY; };

        void set_unit(std::shared_ptr<Unit> unit) override { _unit = unit; };

        int8_t get_strength() const override { return (_unit)?_unit->get_strength():0;}

        std::shared_ptr<Unit> get_unit() const override { return _unit; };
};

/// @brief Tile owned by players even though no city might be connected to them
class TilePlayer: public TileUnit {
    private:
        PlayersEnum _player;
    
    public:
        TilePlayer( int8_t player , 
                    std::shared_ptr<Unit> unit = nullptr,
                    i16Point index = {0,0}) : 
                    _player{static_cast<PlayersEnum>(player)},
                    TileUnit{static_cast<ColorEnum>(ColorEnum::COLOR1_UNCONNECTED + (player*GAP_COLOR_PLAYER)),unit,index}
        {}

        PlayersEnum get_player() const override { return _player; };

        void set_player(PlayersEnum player) override { _player = player; };

        bool turn_bandit() const override;
};

/// @brief Tile which cannot hold units nor be interacted with only deserve decoration purposes
class TileScenery : public Tile {
    private:
        Biome _biome;
        //TODO use something to differentiate forest and ocean
        
    public:
        TileScenery(Biome biome,
                    i16Point index = {0,0}
            ) :
            _biome{biome},
            //TODO change this so it's not necessary to set the index here,
            Tile(ColorEnum::EMPTY,index)
        {}

        ~TileScenery() = default;

        TT get_type() const override { return TT::SCENERY; };
};

/// @brief Tile unowned by players, bandit can set their camp in these
class TileUnowned : public TileUnit {
    public:
        TileUnowned(std::shared_ptr<Unit> unit = nullptr,
                    i16Point index = {0,0}) : 
            TileUnit{ColorEnum::NO_LAND,unit,index}
        {}

        TileUnowned(const shrTile& tileUnit) :
            TileUnit{tileUnit}
        {}

        ~TileUnowned() = default;

        TT get_type() const override { return TT::NPC; };
};


#endif