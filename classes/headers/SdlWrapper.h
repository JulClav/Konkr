#ifndef SDL_WRAPPER_H
#define SDL_WRAPPER_H

#include <SDL.h>
#include "globalInclude.h"

class SdlWrapper{
    private:
        SDL_Window* _window;
        SDL_Renderer* _renderer;
        uint _screenWidth, _screenHeight;
        std::map<enum Color,std::vector<uint8_t>> _colorsUtils;

        void draw_color(SDL_Renderer* renderer, std::vector<uint8_t> color, uint8_t alpha);

    public:
        SdlWrapper(uint width, uint height);
        void init_window();
        void draw_terrain();
        void update_renderer();
        bool process_input();
        void destroy_window();
};

#endif 