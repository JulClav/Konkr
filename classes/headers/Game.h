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


        /// @brief 
        /// @param click 
        /// @param nbCol 
        /// @param nbLines 
        /// @return 
        int get_index_click(Point<int> click, int nbCol, int nbLines);

    public:
        /// @brief 
        Game();

        /// @brief 
        /// @param width
        /// @param height
        /// @return 
        std::vector<Tile> get_terrain(int* width, int* height);

        /// @brief 
        void run_game_loop();
};

#endif
