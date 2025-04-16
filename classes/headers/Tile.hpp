#ifndef TILE_H
#define TILE_H

#include "globalInclude.hpp"
#include "Units.hpp"

enum class TType {
    ERR,
    SCENERY,
    PLAYER,
    NPC
};

using TT = TType;
class Tile;

/// @brief A "using" type for a shared pointer to a Tile object
using shrTile = std::shared_ptr<Tile>;
/// @brief A "using" type for a vector of shared pointers that point to Tile objects
using vecShrTile = std::vector<shrTile>;
/// @brief A "using" type for a shared pointer on vecShrTile (vector of shared pointers pointing at Tile objects)
using uniTerrain = std::unique_ptr<vecShrTile>;


/// @brief A class that represent a tile
class Tile
{
    private:
        i16Point _centroid = {-1,-1};
        ColorEnum _color;
        int8_t _strength = -1;

        int _numCol = 0;
        int _numLines = 0;
        i16Point _indexGrid;


        bool _alreadySeenGameLoop = false;
        bool _highlight = false;


    public:
        /// @brief Constructor for the Tile class
        /// @param color Color of the tile
        Tile(ColorEnum color, i16Point index);

        /// @brief Destructor of the class
        ~Tile();

        operator std::string() const {
            return "pos : " + std::to_string(_indexGrid.x) + ":" + std::to_string(_indexGrid.y) +
               " on grid : [" + std::to_string(_numCol) + "," + std::to_string(_numLines) + "]";
        }
        
        int get_num_col() const;

        int get_num_lines() const;
 
        ColorEnum get_color() const;

        inline void set_color(ColorEnum color) { _color = color; };

        i16Point get_index_grid() const;

        i16Point get_centroid() const;

        bool get_already_seen_gl() const;

        bool get_highlight() const;

        void set_num_grid(int col, int lines);
 
        void set_index_grid(i16Point index);

        void set_centroid(i16Point centroid);

        void set_already_seen_gl(bool alreadySeen);

        void set_highlight(bool highlight);

        virtual TT get_type() const { return TT::ERR; };

        virtual bool unit_on_tile() const { return false; };

        virtual void set_unit(std::shared_ptr<Unit> unit) {};

        virtual std::shared_ptr<Unit> get_unit() const { return nullptr; };
};

#ifdef DEBUG
std::ostream& operator<<(std::ostream& os, const Tile& tile);
#endif

#endif