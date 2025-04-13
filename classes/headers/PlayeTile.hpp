#ifndef PLAYERTILE_H
#define PLAYERTILE_H

#include "Tile.hpp"

class PlayerTile : Tile {
    private:
        std::shared_ptr<Unit> _unit;
        int8_t _player;
};



#endif