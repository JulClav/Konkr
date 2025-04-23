#include "Tile.hpp"

Tile::Tile(ColorEnum color, i16Point index){
    _color = color;
    _indexGrid = index;
}

Tile::Tile(const shrTile& tile) :
    _color{tile->get_color()},
    _indexGrid{tile->get_index_grid()}
{
    
}

Tile::~Tile(){}

std::string to_string(TType type) {
    switch (type) {
        case TType::EMPTY: return "EMPTY";
        case TType::SCENERY: return "SCENERY";
        case TType::PLAYER: return "PLAYER";
        case TType::NPC: return "NPC";
        default: return "UNKNOWN";
    }
}

std::string to_string(Players player) {
    switch (player) {
        case Players::PLAYER1: return "PLAYER1";
        case Players::PLAYER2: return "PLAYER2";
        case Players::PLAYER3: return "PLAYER3";
        case Players::PLAYER4: return "PLAYER4";
        case Players::NPC: return "NPC";
        default: return "UNKNOWN";
    }
}



int Tile::get_num_col() const {return _numCol;}

int Tile::get_num_lines() const {return _numLines;}

ColorEnum Tile::get_color() const {return _color;}

i16Point Tile::get_index_grid() const {return _indexGrid;}

i16Point Tile::get_centroid() const {return _centroid;}

bool Tile::get_already_seen_gl() const {return _alreadySeenGameLoop;}

bool Tile::get_highlight() const {return _highlight;}

void Tile::set_num_grid(int col, int lines){_numCol = col; _numLines = lines;}

void Tile::set_index_grid(i16Point index){_indexGrid = index;}

void Tile::set_centroid(i16Point centroid){_centroid = centroid;}

void Tile::set_already_seen_gl(bool alreadySeen){_alreadySeenGameLoop = alreadySeen;}

void Tile::set_highlight(bool highlight){_highlight = highlight;}

#ifdef DEBUG
std::ostream& operator<<(std::ostream& os, const Tile& tile) {
    os << "grid pos : " <<  tile.get_index_grid() << " on a (" << tile.get_num_col() << "," << tile.get_num_lines() << ") grid  Tile Type : " 
        << to_string(tile.get_type()) << " Player : " << to_string(tile.get_player()) <<  " Unit : " << to_string(tile.get_unit_type());
    return os;
}
#endif

