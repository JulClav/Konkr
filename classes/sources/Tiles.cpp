#include "Tiles.hpp"

bool TilePlayer::turn_bandit() const{
    return get_unit_type() == UT::SUBJECTS && !get_connected();
}