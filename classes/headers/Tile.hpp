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
        Point<int16_t> _centroid = {-1,-1};
        ColorEnum _color;
        int8_t _strength = -1;

        int _numCol = 0;
        int _numLines = 0;
        Point<int16_t> _indexGrid;

        std::weak_ptr<Unit> _strongestAdj;

        bool _alreadySeenGameLoop = false;
        bool _highlight = false;


    public:
        /// @brief Constructor for the Tile class
        /// @param color Color of the tile
        Tile(ColorEnum color, Point<int16_t> index);

        /// @brief Destructor of the class
        ~Tile();
        
        int get_num_col() const;

        int get_num_lines() const;
 
        ColorEnum get_color() const;

        Point<int16_t> get_index_grid() const;

        Point<int16_t> get_centroid() const;

        bool get_already_seen_gl() const;

        bool get_highlight() const;

        void set_num_grid(int col, int lines);
 
        void set_index_grid(Point<int16_t> index);

        void set_centroid(Point<int16_t> centroid);

        void set_already_seen_gl(bool alreadySeen);

        void set_highlight(bool highlight);
};

#endif