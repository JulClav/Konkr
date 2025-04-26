#ifndef GAME_H
#define GAME_H

#include "globalInclude.hpp"
#include "SdlWrapper.hpp"
#include "PlayerHelper.hpp"
#include "Tile.hpp"
#include "MapLoader.hpp"
#include "TileFactory.hpp"
#include <limits.h>

#define NO_CLICK INT_MIN
#define EMPTY_CLICK -1
#define VALID_CLICK_LOWER 0

static constexpr i16Point EVENNEIGH[6] = { {1, 1}, {1, 0}, {1, -1}, {0, -1}, {-1, 0}, {0, 1} };
static constexpr i16Point ODDNEIGH[6] = { {0, 1}, {1, 0}, {0, -1}, {-1, -1}, {-1, 0}, {-1, 1} };

/// @brief A class that contains all the methods and attributs for the konkr game
class Game
{
    private:
        /// @brief Boolean that say if the game loop is active or not
        bool _gameLoop = true;
        
        /// @brief Wrapper that contain methods to draw the game with SDL2
        std::unique_ptr<SdlWrapper> _sdlWrapper;

        /// @brief 
        std::unique_ptr<PlayerHelper> _playerHelper;

        /// @brief 1 dimensional vector of shared pointer of tiles that represent a 2D grid of hexagons
        std::shared_ptr<vecShrTile> _terrain;

        std::shared_ptr<std::vector<std::unique_ptr<Box>>> _boxToDetect = std::make_shared<std::vector<std::unique_ptr<Box>>>();

        /// @brief Index of the hexagone clicked in the grid of tiles
        int _previousIndexClicked = NO_CLICK;

        /// @brief Width of the 2D grid : _terrain
        int _widthGrid = 0;

        /// @brief Height of the 2D grid : _terrain
        int _heightGrid = 0;

        /// @brief  these 3 values are used to compute over a connexe component TODO move in helper
        int _coinStock = 0;
        int _nbBandits = 0;
        int _totalUpkeep = 0;
        
        /// @brief shrTile used for game logic
        shrTile _prevTile = nullptr;
        shrTile _currTile = nullptr;

        /// @brief Compute the centroid for _terrain of hexagons in the screen space
        void compute_centroid();

        /// @brief Compute and return the 6 neighbours of a hexagon
        /// @param currTile hexagon reference
        /// @return A shared pointer vector of the 6-neighbourhoods
        std::unique_ptr<vecShrTile> get_6_neighbours(const shrTile& currTile);

        /// @brief Compute an index from a click position for a visual 2D array of hexagones
        /// @param click position of the click
        /// @param nbCol Number of columns of the grid
        /// @param nbLines Number of lines of the grid
        /// @return Index for an 1D container, -1 if the click point nowhere
        int get_index_click(iPoint click, int nbCol, int nbLines);

        /// @brief Draw with the SDLWrapper a grid of hexagons
        /// @param terrainToDraw Reference to a shared pointers vector of Tiles that represent a part or all the terrain of the game in 1 dimension
        /// @param drawBackground If set to true, draws the same terrain as if the argument is false, but with the Mud color and with a y offset
        /// @param drawHighlight If set to true, the terrain will have the highlight color if the _highlight Tile attribut is set to true 
        void draw_terrain(const std::shared_ptr<vecShrTile>& terrainToDraw, bool drawBackground, bool drawHighlight, bool drawBorder);

        /// @brief Create a shared pointer a tile
        /// @param color Color of the tile
        /// @param numGrid Numero of the tile in the 1 dimensional grid
        /// @return A share pointer of the new object
        shrTile make_tile(ColorEnum color, i16Point numGrid);

        /// @brief Compute the related neighbours of a target tile
        /// @param relatedNeighbours Reference to a vector of shared tiles to which the related tiles will be added.
        /// @param frontieres Reference to a vector of shared tiles to which the frontieres tiles are added.
        /// @param target Target index of the hexagon in _terrain
        void compute_related_neighbours(const std::shared_ptr<vecShrTile>& relatedNeighbours, const std::shared_ptr<vecShrTile>& frontieres, const shrTile& target);

        /// @brief Prepare all tiles in the vector in argument to be highlighted when the next game loop is executed
        /// @param vectorOfTiles vector fo tiles we will set the highlight on
        /// @param value whether highlight should be set to true or false
        void make_highlight(const std::shared_ptr<vecShrTile>& vectorOfTiles, bool value);

        /// @brief return the closest city if the tile is connected to one
        /// @param target tile we want the closest city from
        /// @return if no city return nullptr, else return the shrTile of the city
        std::shared_ptr<Tile> closest_city(const std::shared_ptr<vecShrTile>& relatedNeighbours);

        /// @brief return the strongest neighbour among neighbour having the same player type than the target tile (including himself)
        /// @param target the tile we want the strongest neighbour from
        /// @return a int8_t strength value
        int8_t strongest_neighbour(const shrTile& currTile);

        /// @brief verify if the tile should have walls
        /// @param currTile the tile we want to check
        /// @return true if the tile should be fortified
        bool stronghold_neighbour(const shrTile& currTile);

        /// @brief handle all type of units movements : fusion moving in their 
        /// @param source the tile's on which the unit is moving 
        /// @param destination the destination tile of the movement
        void move_unit(const shrTile& src, int destIndex, const std::shared_ptr<vecShrTile>& connectedTerritory, const std::shared_ptr<vecShrTile>& frontieres);

        // void rewind_move_unit(ActionEnum action );

        /// @brief if possible make a bandit move to a neighbour tile
        /// @param target the tile on which the bandit stand
        void bandit_move(const shrTile& target);

        void temp_init();
        
        /// @brief make a tile take over another tile
        /// @param taking the tile taking possession taking should always be a playerTile
        /// @param taken the tile being taken
        void overtake(const shrTile& taking ,int takenIndex);

        std::unique_ptr<std::vector<float>> get_pourcentage_color();

        /// @brief initiate _playerHelper current player turn
        void init_turn();

        /// @brief update connections of each players cities 
        /// @param init 
        void game_update_connections(bool init);

        /// @brief end _playerHelper current player turn
        void end_turn();

        /// @brief Compute and return the neighbours WIP to replace 6_neighbours
        /// @param currTile hexagon reference
        /// @return A uniqe pointer vector of the neighbours
        std::unique_ptr<vecShrTile> get_neighbours(const shrTile& currTile);

        /// @brief return whether the index is in map or not
        /// @param index index given
        /// @return true if index is in map false either
        bool coord_in_map(i16Point index);

        /// @brief turn and index into the coord of this index
        /// @param index index of a tile in the map vector
        /// @return i16Point coordinates of the index tile in the 2D grid 
        i16Point index_to_coord(int index) { return i16Point{static_cast<int16_t>(index % _widthGrid), static_cast<int16_t>(index / _widthGrid) } ;}

        /// @brief turn a coordinate into an index for the map vector
        /// @param coord i16Point coordinate of a tile on the 2D grid
        /// @return int index of a tile in the map vector
        int coord_to_index(i16Point coord){ return coord.x + coord.y*_widthGrid; }


        /// @brief WILL BE MOVETO AN APPROPRIATE HELPER
        void reset_nb_bandits() { _nbBandits = 0; }
        int get_nb_bandits() const { return _nbBandits; }
        void increase_nb_bandits() { _nbBandits ++; }

        int get_coin_stock() const { return _coinStock; }
        void reset_coin_stock() { _coinStock = 0; }
        void increase_coin_stock(int coinsToAdd) { _coinStock += coinsToAdd; }

        void reset_total_upkeep() { _totalUpkeep = 0; }
        int get_total_upkeep() const { return _totalUpkeep; }
        void increase_total_upkeep(int upkeepToAdd) { _totalUpkeep += upkeepToAdd; }
    

    public:
        /// @brief Constructor of the class
        Game();

        /// @brief Destructor of the class
        ~Game();

        /// @brief Game loop of the game
        void run_game_loop();
};

#endif
