#ifndef GAME_H
#define GAME_H

#include "SdlWrapper.h"
#include "Tile.h"
#include <limits.h>

#define NO_CLICK INT_MIN
#define EMPTY_CLICK -1

/// @brief A class that contains all the methods and attributs for the konkr game
class Game
{
    private:
        /// @brief Boolean that say if the game loop is active or not
        bool _gameLoop = true;
        
        /// @brief Wrapper that contain method to draw the game with SDL2
        SdlWrapper* _sdlWrapper = nullptr;

        /// @brief Index of the hexagone clicked in the grid of tiles
        int _indexClicked = NO_CLICK;

        /// @brief Compute the centroid for a given grid of hexagons in the screen space
        /// @param t The grid of hexagon
        /// @param nbCol Number of columns of the grid
        /// @param nbLines Number of lines of the grid
        /// @return The same vector of tile but all the attributs of his elements are initialized
        std::vector<Tile> compute_centroid(std::vector<Tile> t, int nbCol, int nbLines);

        /// @brief Compute and return the 6 neighbours of a hexagon
        /// @param terrain Grid of the hexagons
        /// @param nbColGrid Number of columns of the grid
        /// @param nbLinesGrid Number of lines of the grid
        /// @param numCol Index of the hexagone in the grid
        /// @param numLines Index of the hexagon in the grid
        /// @return A vector of neighbours hexagon
        std::vector<Tile> get_6_neighbours(std::vector<Tile> terrain, int nbColGrid, int nbLinesGrid, int numCol, int numLines);

        /// @brief Compute an index from a click position for a visual 2D array of hexagones
        /// @param terrain 2D array/Grid
        /// @param click position of the click
        /// @param nbCol Number of columns of the grid
        /// @param nbLines Number of lines of the grid
        /// @return Index for an 1D container, -1 if the click point nowhere
        int get_index_click(std::vector<Tile> terrain, Point<int> click, int nbCol, int nbLines);

        /// @brief Draw in _window the terrain that represent a grid of hexagons
        /// @param terrain Vector of hexagons
        /// @param nbCol Number of columns of the grid
        /// @param nbLines Number of lines of the grid
        /// @param drawBackground Boolean : true if we drawing the background for the hexagon, false otherwise
        /// @param clickIndex Index of a click
        void draw_terrain(std::vector<Tile> terrain, int nbCol, int nbLines, bool drawBackground, int clickIndex);

        /// @brief Temporary method, to link with the map loader
        std::vector<Tile> get_terrain(int* width, int* height);

    public:
        /// @brief Constructor of the class
        Game();

        /// @brief Game loop of the game
        void run_game_loop();
};

#endif
