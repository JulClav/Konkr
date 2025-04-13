#ifndef GAME_H
#define GAME_H

#include "SdlWrapper.hpp"
#include "Tile.hpp"
#include <limits.h>

#define NO_CLICK INT_MIN
#define EMPTY_CLICK -1

/// @brief A class that contains all the methods and attributs for the konkr game
class Game
{
    private:
        /// @brief Boolean that say if the game loop is active or not
        bool _gameLoop = true;
        
        /// @brief Wrapper that contain methods to draw the game with SDL2
        std::unique_ptr<SdlWrapper> _sdlWrapper = nullptr;

        /// @brief Index of the hexagone clicked in the grid of tiles
        int _indexClicked = NO_CLICK;

        /// @brief Compute the centroid for a given grid of hexagons in the screen space
        /// @param t  Reference to a shared pointers vector of Tiles that represent the terrain of the game
        /// @param nbCol Number of columns of the grid
        /// @param nbLines Number of lines of the grid
        void compute_centroid(std::vector<std::shared_ptr<Tile>>& t, int nbCol, int nbLines);

        /// @brief Compute and return the 6 neighbours of a hexagon
        /// @param terrain Reference to a shared pointers vector of Tiles that represent the terrain of the game
        /// @param nbColGrid Number of columns of the grid
        /// @param nbLinesGrid Number of lines of the grid
        /// @param numCol Index of the hexagone in the grid
        /// @param numLines Index of the hexagon in the grid
        /// @return A shared pointer vector of the 6-neighbourhoods
        std::vector<std::shared_ptr<Tile>> get_6_neighbours(std::vector<std::shared_ptr<Tile>>& terrain, int nbColGrid, int nbLinesGrid, int numCol, int numLines);

        /// @brief Compute an index from a click position for a visual 2D array of hexagones
        /// @param terrain Reference to a shared pointers vector of Tiles that represent the terrain of the game
        /// @param click position of the click
        /// @param nbCol Number of columns of the grid
        /// @param nbLines Number of lines of the grid
        /// @return Index for an 1D container, -1 if the click point nowhere
        int get_index_click(std::vector<std::shared_ptr<Tile>>& terrain, Point<int> click, int nbCol, int nbLines);

        /// @brief Draw in _window the terrain that represent a grid of hexagons
        /// @param terrain Reference to a shared pointers vector of Tiles that represent the terrain of the game
        /// @param nbCol Number of columns of the grid
        /// @param nbLines Number of lines of the grid
        /// @param drawBackground Boolean : true if we drawing the background for the hexagon, false otherwise
        /// @param clickIndex Index of a click
        void draw_terrain(std::vector<std::shared_ptr<Tile>>& terrain, int nbCol, int nbLines, bool drawBackground, int clickIndex);

        /// @brief Create a shared pointer a tile
        /// @param centroid Centroid of the tile
        /// @param color Color of the tile
        /// @param strenght Strength of the tile
        /// @param numGrid Numero of the tile in the 1 dimensional grid
        /// @return 
        std::shared_ptr<Tile> make_tile(Point<int16_t> centroid, ColorEnum color, int8_t strenght, Point<int16_t> numGrid);

        /// @brief Temporary method. TODO : link with the map loader
        void get_terrain(std::vector<std::shared_ptr<Tile>>& t, int* width, int* height);

    public:
        /// @brief Constructor of the class
        Game();

        /// @brief Game loop of the game
        void run_game_loop();
};

#endif
