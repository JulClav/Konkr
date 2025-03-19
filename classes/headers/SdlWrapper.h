#ifndef SDL_WRAPPER_H

#include <SDL.h>
#include <iostream>

class SdlWrapper{
    private:
        SDL_Window* _window;
        uint _screenWidth, _screenHeight;

    public:
        void init_window();
        SdlWrapper(uint width, uint height);
        bool process_input();
};

#endif 