#ifndef TILE_HPP
#define TILE_HPP

#include "globalInclude.hpp"
#include "Units.hpp"

/// @brief Type of tile
enum class TType {
    EMPTY,
    SCENERY,
    PLAYER,
    NPC
};

/// @brief Enumeration of the players
enum PlayersEnum {
    PLAYER1,
    PLAYER2,
    PLAYER3,
    PLAYER4,
    NPC,
};

/// @brief Enumeration of the type of highlighting
enum HighlightEnum{
    NO_HIGHTLIGHT_VALUE,
    HIGHLIGHT_VALUE,
    MARKER_VALUE
};

std::string to_string(PlayersEnum player);

std::string to_string(TType type);

using TT = TType;
class Tile;

/// @brief A "using" type for a shared pointer to a Tile object
using shrTile = std::shared_ptr<Tile>;
/// @brief A "using" type for a vector of shared pointers that point to Tile objects
using vecShrTile = std::vector<shrTile>;
/// @brief A "using" type for a shared pointer on vecShrTile (vector of shared pointers pointing at Tile objects)
using shrTerrain = std::shared_ptr<vecShrTile>;

/// @brief A class that represent a tile
class Tile
{
    private:
        i16Point _centroid = {-1,-1};
        ColorEnum _color;
        int8_t _strength = -1;

        int _numCol = 0;
        int _numLines = 0;
        i16Point _indexGrid = {0, 0};


        bool _alreadySeenGameLoop = false;
        HighlightEnum _highlight = NO_HIGHTLIGHT_VALUE;
        bool _connected = false;
        bool _coinTaken = false;


    public:
        /// @brief Constructor for the Tile class
        /// @param color Color of the tile
        /// @param index index of the tile in the game hexagonal grid
        Tile(ColorEnum color, i16Point index);

        /// @brief copy constructor
        /// @param copy the tile to_copy
        Tile(const shrTile& copy);

        /// @brief Destructor of the class
        ~Tile();

        operator std::string() const {
            return "pos : " + std::to_string(_indexGrid.x) + ":" + std::to_string(_indexGrid.y) +
               " on grid : [" + std::to_string(_numCol) + "," + std::to_string(_numLines) + "] Tile Type : " 
               + to_string(get_type()) + " Player : " + to_string(get_player()) +  " Unit : " + to_string(get_unit_type());
        }
        
        int get_num_col() const;

        int get_num_lines() const;
 
        ColorEnum get_color() const;

        inline void set_color(ColorEnum color) { _color = color; };

        i16Point get_index_grid() const;

        i16Point get_centroid() const;

        bool get_already_seen_gl() const;

        HighlightEnum get_highlight() const {return _highlight;}

        void set_num_grid(int col, int lines);
 
        void set_index_grid(i16Point index);

        void set_centroid(i16Point centroid);

        void set_already_seen_gl(bool alreadySeen);

        void set_highlight(HighlightEnum value){_highlight = value;}

        inline void set_connected(bool connected) { _connected = connected; }

        inline bool get_connected() const { return _connected; }

        inline void set_coin_taken(bool coinTaken) { _coinTaken = coinTaken; }

        inline bool get_coin_taken() const { return _coinTaken; }

        /// @brief return the Type of the tile should be overloaded in inherited tiles
        /// @return No tile should be just a Tile hence is why we return an ERR in TIle
        virtual TT get_type() const { return TT::EMPTY; };

        /// @brief check if a unit is on the Tile
        /// @return False if a Unit is on the Tile True if there is a unit
        virtual UT get_unit_type() const { return UT::EMPTY; };

        virtual int8_t get_strength() const { return 0;}

        /// @brief set a unit on this tile
        /// @param unit the unit we want to affect to the Tile
        virtual void set_unit(std::shared_ptr<Unit> unit) {};

        /// @brief get the unit currently on the tile
        /// @return shared_ptr to the unit on the tile
        virtual std::shared_ptr<Unit> get_unit() const { return nullptr; };

        /// @brief return the player on the tile
        /// @return PlayersEnum enum value
        virtual PlayersEnum get_player() const { return PlayersEnum::NPC; };

        /// @brief set the player on the tile
        /// @param player the new player owning the tile
        virtual void set_player(PlayersEnum player) { };

        /// @brief help determine whether the unit will turn to bandit at the end of turn
        /// @return true if unit is going to turn into bandit
        virtual bool turn_bandit() const { return false; }

};

#ifdef DEBUG
std::ostream& operator<<(std::ostream& os, const Tile& tile);
#endif

#endif