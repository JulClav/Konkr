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
        void run_game_loop();
};

#endif
