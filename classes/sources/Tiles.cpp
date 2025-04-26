#include "Tiles.hpp"


TileUnit::TileUnit(const shrTile& tileUnit) :
    _unit{tileUnit->get_unit()},
    Tile(tileUnit)
{}


bool TilePlayer::turn_bandit() const{
    return get_unit_type() == UT::SUBJECTS && (!get_connected() || get_unit()->is_rebelling());
}