#include "Tile.hpp"

Tile::Tile(ColorEnum color, i16Point index){
    _color = color;
    _indexGrid = index;
}

Tile::~Tile(){}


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
    os << "grid pos : " <<  tile.get_index_grid() << " on a (" << tile.get_num_col() << "," << tile.get_num_lines() << ") grid";
    return os;
}
#endif

