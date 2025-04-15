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
        vecShrTile _terrain;

        /// @brief Index of the hexagone clicked in the grid of tiles
        int _indexClicked = NO_CLICK;

        int _widthGrid = 0;
        int _heightGrid = 0;

        /// @brief Compute the centroid for _terrain of hexagons in the screen space
        void compute_centroid();

        /// @brief Compute and return the 6 neighbours of a hexagon
        /// @param numCol X index of the hexagon in the grid
        /// @param numLines Y index of the hexagon in the grid
        /// @return A shared pointer vector of the 6-neighbourhoods
        vecShrTile get_6_neighbours(int numCol, int numLines);

        /// @brief Compute an index from a click position for a visual 2D array of hexagones
        /// @param click position of the click
        /// @param nbCol Number of columns of the grid
        /// @param nbLines Number of lines of the grid
        /// @return Index for an 1D container, -1 if the click point nowhere
        int get_index_click(iPoint click, int nbCol, int nbLines);

        /// @brief Draw with the SDLWrapper a grid of hexagons
        /// @param terrainToDraw Reference to a shared pointers vector of Tiles that represent a part or all the terrain of the game in 1 dimension
        /// @param drawBackground If set to true, draws the same terrain as if the argument is false, but with the Mud color and with a y offset.
        /// @param drawHighlight 
        void draw_terrain(vecShrTile& terrainToDraw, bool drawBackground, bool drawHighlight);

        /// @brief Create a shared pointer a tile
        /// @param color Color of the tile
        /// @param numGrid Numero of the tile in the 1 dimensional grid
        /// @return A share pointer of the new object
        shrTile make_tile(ColorEnum color, i16Point numGrid);

        /// @brief Temporary method. TODO : link with the map loader
        void get_terrain(vecShrTile& t);

        void compute_related_neighbours(vecShrTile& relatedNeighbours, int target);

        void make_highlight(vecShrTile relatedNeighbours);

    public:
        /// @brief Constructor of the class
        Game();

        /// @brief Destructor of the class
        ~Game();

        /// @brief Game loop of the game
        void run_game_loop();
};

#endif
