#ifndef PLAYERTILE_H
#define PLAYERTILE_H

#include "Tile.hpp"

class PlayerTile : Tile {
    private:
        std::shared_ptr<Unit> _unit;
        int8_t _player;
    
    public:
        PlayerTile( std::shared_ptr<Unit> unit, 
                    int8_t player) : 
                    _unit{unit},
                    _player{player}
        {
            
        }
};



#endif