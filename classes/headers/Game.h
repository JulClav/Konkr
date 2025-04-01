#ifndef GAME_H
#define GAME_H

#include "SdlWrapper.h"
#include "Tile.h"

class Game
{
    private:
        /// @brief 
        bool _gameLoop = true;
        
        /// @brief 
        SdlWrapper* _sdlWrapper = nullptr;

        /// @brief 
        /// @param t 
        /// @param nbCol
        /// @param nbLines
        /// @return 
        std::vector<Tile> compute_centroid(std::vector<Tile> t, int nbCol, int nbLines);

        /// @brief Compute and return the 6 neighbours of a hexagon
        /// @param terrain Grid of the hexagons
        /// @param nbColGrid Number of columns of the grid
        /// @param nbLinesGrid Number of lines of the grid
        /// @param numCol Index of the hexagone in the grid
        /// @param numLines Index of the hexagon in the grid
        /// @return A vector of neighbours hexagon
        std::vector<Tile> get_6_neighbours(std::vector<Tile> terrain, int nbColGrid, int nbLinesGrid, int numCol, int numLines);

        /// @brief 
        /// @param click 
        /// @param nbCol 
        /// @param nbLines 
        /// @return 
        int get_index_click(Point<int> click, int nbCol, int nbLines);

        /// @brief Draw in _window the terrain that represent a grid of hexagons
        /// @param terrain Vector of hexagons
        /// @param nbCol Number of columns of the grid
        /// @param nbLines Number of lines of the grid
        /// @param drawBackground Boolean : true if we drawing the background for the hexagon, false otherwise
        /// @param index
        void draw_terrain(std::vector<Tile> terrain, int nbCol, int nbLines, bool drawBackground, int index);

        /// @brief 
        /// @param width
        /// @param height
        /// @return 
        std::vector<Tile> get_terrain(int* width, int* height);

    public:
        /// @brief 
        Game();

        /// @brief 
        void run_game_loop();
};

#endif
