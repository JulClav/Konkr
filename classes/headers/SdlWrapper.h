#ifndef SDL_WRAPPER_H

#include <SDL.h>
#include "globalInclude.h"

class SdlWrapper{
    private:
        SDL_Window* _window;
        SDL_Surface* _wSurface;
        uint _screenWidth, _screenHeight;

    public:
        SdlWrapper(uint width, uint height);
        void init_window();
        void update_surface();
        bool process_input();
        void destroy_window();
};

#endif 