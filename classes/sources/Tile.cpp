#include "Tile.h"

Tile::Tile(Point centroid, ColorEnum color, int8_t strenght){
    _centroid = centroid;
    _color = color;
    _strength = -1;
    _numCol = 0;
    _numLines = 0;
}


int Tile::get_num_col() const {return _numCol;}

int Tile::get_num_lines() const {return _numLines;}

ColorEnum Tile::get_color() const {return _color;};

Point Tile::get_centroid() const {return _centroid;}

void Tile::set_num_grid(int col, int lines){_numCol = col; _numLines = lines;}

void Tile::set_centroid(Point centroid){_centroid = centroid;}