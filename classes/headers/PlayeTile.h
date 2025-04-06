#ifndef PLAYERTILE_H
#define PLAYERTILE_H

#include "Tile.h"

class PlayerTile : Tile {
    private:
        std::shared_ptr<Unit> _unit;
        int8_t _player;
};



#endif