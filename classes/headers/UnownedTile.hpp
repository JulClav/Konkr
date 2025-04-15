#ifndef UNOWNEDTILE_H
#define UNOWNEDTILE_H

#include "Tile.hpp"

class UnownedTile : Tile {
    private:
        std::shared_ptr<Unit> _unit;
    public:
        UnownedTile(std::shared_ptr<Unit> unit ):
        _unit{unit};
        {}
};



#endif