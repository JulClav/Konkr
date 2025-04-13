#ifndef TILE_H
#define TILE_H

#include "globalInclude.hpp"
#include "Unit.hpp"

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
        std::vector<std::shared_ptr<Tile>> colored_neighbours;


    public:
        /// @brief Constructor for the Tile class
        /// @param centroid Coordinates (x,y) of the center of the tile
        /// @param color Color of the tile
        /// @param strenght Strength of the tile (if the tile is empty, it should be -1)
        Tile(Point<int16_t> centroid, ColorEnum color, int8_t strenght, Point<int16_t> index);
        
        /// @brief 
        /// @return 
        int get_num_col() const;

        /// @brief 
        /// @return 
        int get_num_lines() const;

        /// @brief 
        /// @return 
        ColorEnum get_color() const;

        /// @brief 
        /// @return 
        Point<int16_t> get_index_grid() const;

        /// @brief 
        /// @return 
        Point<int16_t> get_centroid() const;

        /// @brief 
        /// @param col 
        /// @param lines 
        void set_num_grid(int col, int lines);

        /// @brief 
        void set_index_grid(Point<int16_t> index);

        /// @brief 
        /// @param centroid 
        void set_centroid(Point<int16_t> centroid);
};

#endif