#ifndef GAME_H
#define GAME_H

#include "SdlWrapper.h"

class Game
{
    private:
        bool _gameLoop = true;
        SdlWrapper* _sdlWrapper = nullptr;

    public:
        Game();
        std::vector<enumColor> get_terrain();
        void run_game_loop();
};

#endif
