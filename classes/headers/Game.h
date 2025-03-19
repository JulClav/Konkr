#ifndef GAME_H

#include <iostream>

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
