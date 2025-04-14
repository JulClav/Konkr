#ifndef TILE_H
#define TILE_H

#include "globalInclude.hpp"
#include "Unit.hpp"

class Tile;

/// @brief A "using" type for a shared pointer to a Tile object
using shrTile = std::shared_ptr<Tile>;
/// @brief A "using" type for a vector of shared pointers that point to Tile objects
using vecShrTile = std::vector<shrTile>;


/// @brief A class that represent a tile
class Tile
{
    private:
        Point<int16_t> _centroid;

        ColorEnum _color;

        int8_t _strength;

        int _numCol;

        int _numLines;

        Point<int16_t> _indexGrid;

        std::weak_ptr<Unit> _strongestAdj;

        /// @brief Vector of pointers into connexe neighbours with the same color
        std::unique_ptr<vecShrTile> _colored_neighbours;


    public:
        /// @brief Constructor for the Tile class
        /// @param centroid Coordinates (x,y) of the center of the tile
        /// @param color Color of the tile
        /// @param strenght Strength of the tile (if the tile is empty, it should be -1)
        Tile(Point<int16_t> centroid, ColorEnum color, int8_t strenght, Point<int16_t> index);
        
        int get_num_col() const;

        int get_num_lines() const;
 
        ColorEnum get_color() const;

        Point<int16_t> get_index_grid() const;

        Point<int16_t> get_centroid() const;

        vecShrTile& get_colored_neighbours() const;

        void set_num_grid(int col, int lines);
 
        void set_index_grid(Point<int16_t> index);

        void set_centroid(Point<int16_t> centroid);

        void set_colored_neighbours(std::unique_ptr<vecShrTile> colored_neighbours);
};

#endif