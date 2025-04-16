#ifndef TILES_H
#define TILES_H

#include "Tile.hpp"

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

        inline TT get_type() const { return TT::PLAYER; };

        inline bool unit_on_tile() const { return _unit != nullptr; };

        inline void set_unit(std::shared_ptr<Unit> unit) { _unit = unit; };

        inline std::shared_ptr<Unit> get_unit() { return _unit; };

};

/// @brief Tile which cannot hold units nor be interacted with only deserve decoration purposes
class TileScenery : public Tile {
    private:
        uint8_t _biome;
        //TODO use something to differentiate forest and ocean
        
    public:
        TileScenery(uint8_t biome) :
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

        inline TT getType() const { return TT::NPC; };

        inline bool unit_on_tile() const { return _unit != nullptr; };

        inline void set_unit(std::shared_ptr<Unit> unit) { _unit = unit; };

        inline std::shared_ptr<Unit> get_unit() { return _unit; };
};


#endif