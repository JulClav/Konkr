#ifndef GAME_HPP
#define GAME_HPP

#include "globalInclude.hpp"
#include "SdlWrapper.hpp"
#include "PlayerHelper.hpp"
#include "Tile.hpp"
#include "MapLoader.hpp"
#include "TileFactory.hpp"

#include <tuple>
#include <limits.h>
#include <functional>
#include <concepts>
#include <optional>

#define NO_CLICK INT_MIN
#define EMPTY_CLICK -1
#define VALID_CLICK_LOWER 0

constexpr auto isCity = [](const shrTile& tile) {
    return tile->get_unit_type() == UT::CITY;
};
constexpr auto alwaysFalse = [](const shrTile& tile) { return false; };

constexpr auto isCamp = [](const shrTile& tile) {
    return tile->get_unit_type() == UT::CAMP;
};



/// @brief A class that contains all the methods and attributs for the konkr game
class Game
{
    private:
        /// @brief Boolean that say if the game loop is active or not
        bool _gameLoop = true;
        
        /// @brief Wrapper that contain methods to draw the game with SDL2
        std::unique_ptr<SdlWrapper> _sdlWrapper;

        /// @brief 
        std::shared_ptr<PlayerHelper> _playerHelper;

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

        /// @brief Pointer to a shopping unit struct that isn't null if there is currently a unit that is been drag and drop
        std::shared_ptr<ShoppingUnit> _dragDropUnit = std::make_shared<ShoppingUnit>();
        
        /// @brief shrTile used for game logic
        shrTile _prevTile = nullptr;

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
        template<std::integral T>
        int get_index_click(vec2_t<T> click, int nbCol, int nbLines);

        void draw_terrain(const std::shared_ptr<vecShrTile>& terrainToDraw, DrawType typeOfDrawingTile, DrawTypeLocation location);

        /// @brief Create a shared pointer a tile
        /// @param color Color of the tile
        /// @param numGrid Numero of the tile in the 1 dimensional grid
        /// @return A share pointer of the new object
        shrTile make_tile(ColorEnum color, i16Point numGrid);

        /// @brief Prepare all tiles in the vector in argument to be highlighted when the next game loop is executed
        /// @param vectorOfTiles vector fo tiles we will set the highlight on
        /// @param value whether highlight should be set to NO_HIGHLIGHT, HIGHLIGHT or MARKER
        void make_highlight(const std::shared_ptr<vecShrTile>& vectorOfTiles, HighlightEnum value);

        /// @brief return the closest city of a set of related tiles
        /// @param relatedNeighbours vector of tiles. Each one should be a neighbour of another one in the vector.
        /// @return if no city return nullptr, else return a shrTile of cities
        std::shared_ptr<Tile> closest_city(const std::shared_ptr<vecShrTile>& relatedNeighbours);

        /// @brief return the tile of closest city connected to tile
        /// @param tile tile we want the closest city from
        /// @return shared_ptr to the closest_city, if no city return nullptr
        shrTile closest_city(shrTile tile);

        /// @brief return the strongest neighbour among neighbour having the same player type than the target tile (including himself)
        /// @param currTile the tile we want the strongest neighbour from
        /// @return a int8_t strength value
        int8_t strongest_neighbour(const shrTile& currTile);

        /// @brief verify if the tile should have walls
        /// @param currTile the tile we want to check
        /// @return true if the tile should be fortified
        bool stronghold_neighbour(const shrTile& currTile);

        std::unique_ptr<std::vector<bool>> stronghold_neighbours(const shrTile& currTile){
            std::unique_ptr<vecShrTile> neighbours = get_6_neighbours(currTile);
            std::unique_ptr<std::vector<bool>> strongholdNeighbours = std::make_unique<std::vector<bool>>();
            strongholdNeighbours->reserve(7);
            
            for(vecShrTile::iterator it = neighbours->begin(); it != neighbours->end(); ++it){
                strongholdNeighbours->push_back(stronghold_neighbour((*it)));
            }

            strongholdNeighbours->push_back(stronghold_neighbour(currTile));
            return std::move(strongholdNeighbours);
        }

        
        /// @brief handle all type of units movements : fusion moving in their 
        /// @param src Source tile
        /// @param destIndex Index of the destination tile
        /// @param connectedTerritory Related neighbours of the source tile
        /// @param frontier Frontier of the related neighbours. The tile points by destIndex should be in.
        /// @return If the unit has moved, we return true, otherwise false
        bool move_unit(const shrTile& src, int destIndex, const std::shared_ptr<vecShrTile>& connectedTerritory, const std::shared_ptr<vecShrTile>& frontier);

        /// @brief if possible make a bandit move to a neighbour tile
        /// @param target the tile on which the bandit stand
        void bandit_move(const shrTile& target);

        /// @brief make a tile take over another tile
        /// @param taking the tile taking possession taking should always be a playerTile
        /// @param takenIndex index of the taken tile
        void overtake(const shrTile& taking, int takenIndex);

        /// @brief See all tiles and get the pourcentage of connected tiles for each player
        /// @return A unique pointer on a vector of pourcentage. The size of the vector depends on the number of players.
        std::unique_ptr<std::vector<float>> get_pourcentage_color();

        /// @brief initiate _playerHelper current player turn
        void init_turn();

        /// @brief Update the money for the current player
        void update_money();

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

        /// @brief function handling most of the proximity computing return vector of all neighbouring tiles satisfying search condition
        /// NOTE THAT having frontier as a nullptr construct a neighbouring vector of all the tiles connected from the nearest to the farthest
        /// @param origin the tile from which we start the connexe component construction
        /// @param neighbouring shared_ptr on the vector holding all proximity checks
        /// @param frontier if you want neighbouring to not be restrained over a player territory set this to nullptr
        /// @param range the max range we extend the search to, if set to 0, no range limit
        /// @param searchCondition function taking an shrTile arg and returning a boolean
        /// @param stopOnFind boolean to decide if we stop whenever the searchCondition is true
        /// @return the index in the neighbouring vector of the first tile satisfying endCondition
        shrTerrain get_neighbouring_map(shrTile origin, shrTerrain neighbouring, shrTerrain frontier, 
            int range = 0, std::function<bool(const shrTile&)> searchCondition = alwaysFalse, 
            bool stopOnFind = false
        );

        /// @brief  detect the closest bandit camp from a given tile
        /// @param tile the tile from which we want the closest camp
        /// @return the closest camp
        shrTile closest_camp(shrTile tile);

        /// @brief WILL BE MOVED TO AN APPROPRIATE HELPER
        inline void reset_nb_bandits() { _nbBandits = 0; }
        inline int get_nb_bandits() const { return _nbBandits; }
        inline void increase_nb_bandits() { _nbBandits ++; }

        inline int get_coin_stock() const { return _coinStock; }
        inline void reset_coin_stock() { _coinStock = 0; }
        inline void increase_coin_stock(int coinsToAdd) { _coinStock += coinsToAdd; }

        inline void reset_total_upkeep() { _totalUpkeep = 0; }
        inline int get_total_upkeep() const { return _totalUpkeep; }
        inline void increase_total_upkeep(int upkeepToAdd) { _totalUpkeep += upkeepToAdd; }

        /// @brief return wether the rebelling conditions are met or not
        /// @return true if rebeeling conditions met false either
        inline bool rebelling_condition_met(int golds,int land_size,int nb_bandits,int upkeep) const { return (golds+land_size) < (nb_bandits + upkeep); }

        /// @brief update coin stock update bandits and upkeep depending on the tile content
        /// @param tile tile used to update
        void update_territory_infos(const shrTile& tile);

        /// @brief Reset the drag and drop attribut _dragDropUnit
        void reset_drag_drop(){
            _dragDropUnit->cost = 0;
            _dragDropUnit->texName = "";
            if(_dragDropUnit->tile != nullptr){
                if(_dragDropUnit->tile->get_unit() != nullptr)
                    _dragDropUnit->tile->get_unit()->set_visibility(true);
            }
            _dragDropUnit->tile = nullptr;
        }

        /// @brief Mark shrTerrain for futur highlight purpose and call update money
        /// @param tile Tile of the terrain we want to highlight
        /// @param relatedNeighbours for current player, if selected
        /// @param frontier for current player, if selected
        /// @return City hall for the terrain that tile is part
        shrTerrain compute_highlight_related_money(const shrTile& tile, const shrTerrain& relatedNeighbours, const shrTerrain& frontier);

        /// @brief Handle the promotion if a purchasing is asking
        /// @param index Index of the clicked tile
        /// @param unitClicked Unit that is on the clicked tile
        /// @param relatedNeighbours for current player, if selected. Need to have been recalculated before the call of the method
        /// @param frontier for current player, if selected. Need to have been recalculated before the call of the method
        /// @param clickedTile Clicked tile
        void drag_drop_handle_and_promotion(int index, shrUnit unitClicked, shrTerrain relatedNeighbours, shrTerrain frontier, const shrTile& clickedTile);

        /// @brief Handle the purchasing in and outside the current player terrain but without a unit on it
        /// @param targetTile Target tile
        /// @param targetIndex Tile where the selected unit was
        /// @param relatedNeighbours for current player, if selected. Need to have been recalculated before the call of the method
        /// @param frontier for current player, if selected. Need to have been recalculated before the call of the method
        /// @param citiesHall Cities hall of the current player
        void drag_drop_handle_purchasing(shrTile targetTile, int targetIndex, shrTerrain relatedNeighbours, shrTerrain frontier, shrTerrain citiesHall);

        /// @brief Clear shrTerrain
        /// @param relatedNeighbours  for current player, if selected. Will be empty after the call of the function
        /// @param frontier  for current player, if selected. Will be empty after the call of the function
        void reset_related_terrain(const shrTerrain& relatedNeighbours, const shrTerrain& frontier){
            make_highlight(relatedNeighbours, NO_HIGHTLIGHT_VALUE);
            relatedNeighbours->clear();
            make_highlight(frontier, NO_HIGHTLIGHT_VALUE);
            frontier->clear();
        }

        /// @brief Handle all the computing system
        /// @param index Index of the tile clicked
        /// @param relatedNeighbours for current player, if selected
        /// @param frontier for current player, if selected
        void click_computing(int index, shrTerrain relatedNeighbours, shrTerrain frontier);

        /// @brief Pay a unit
        /// @param citiesHall Cities hall of the current player 
        void shopping_unit(shrTerrain citiesHall);

        /// @brief Check if we have only 1 player left
        /// @return Return the winner Player, or nullptr if the game isn't finished yet
        std::shared_ptr<Player> check_if_end_game();
        
    public:
        /// @brief Constructor of the class
        Game();

        /// @brief Destructor of the class
        ~Game();

        /// @brief Game loop of the game
        void run_game_loop();
};



#endif
