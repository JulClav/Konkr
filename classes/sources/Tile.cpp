#include "Tile.hpp"

Tile::Tile(ColorEnum color, Point<int16_t> index){
    _color = color;
    _indexGrid = index;
}


int Tile::get_num_col() const {return _numCol;}

int Tile::get_num_lines() const {return _numLines;}

ColorEnum Tile::get_color() const {return _color;}

Point<int16_t> Tile::get_index_grid() const {return _indexGrid;}

Point<int16_t> Tile::get_centroid() const {return _centroid;}

vecShrTile& Tile::get_colored_neighbours() const {return *_colored_neighbours;}

bool Tile::get_already_seen_gl() const {return _alreadySeenGameLoop;}

bool Tile::get_highlight() const {return _highlight;}


void Tile::set_num_grid(int col, int lines){_numCol = col; _numLines = lines;}

void Tile::set_index_grid(Point<int16_t> index){_indexGrid = index;}

void Tile::set_centroid(Point<int16_t> centroid){_centroid = centroid;}

void Tile::set_colored_neighbours(std::unique_ptr<vecShrTile> colored_neighbours){_colored_neighbours = std::move(colored_neighbours);}

void Tile::set_already_seen_gl(bool alreadySeen){_alreadySeenGameLoop = alreadySeen;}

void Tile::set_highlight(bool highlight){_highlight = highlight;}
