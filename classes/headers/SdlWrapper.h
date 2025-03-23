#ifndef SDL_WRAPPER_H
#define SDL_WRAPPER_H

#include <SDL.h>
#include <SDL2_gfxPrimitives.h>
#include "globalInclude.h"

typedef struct st_vertex {
    Sint16 x;
    Sint16 y;
} Vertex;

class SdlWrapper{
    private:
        SDL_Window* _window;
        SDL_Renderer* _renderer;
        uint _screenWidth, _screenHeight;
        std::map<enum enumColor,std::vector<uint8_t>> _colorsUtils;

        Sint16 _maxZoomRayHexagon = 100.f;
        Sint16 _minZoomRayHexagon = 20.f;
        Sint16 _rayHexagon = 50.f;
        Sint16 _rayStep = 5.f;
        float _radiusHalfCircle = 0.25f;

        void draw_poly_vertices(std::vector<Vertex> vertices, std::vector<uint8_t> color, uint8_t alpha);
        void draw_poly(Sint16 xCenter, Sint16 yCenter, std::vector<uint8_t> color, uint8_t alpha);
        void construct_interpolation(Vertex p1, Vertex p2, std::vector<Vertex>& vertices);
        std::vector<enumColor> get_6_neighbors(std::vector<enumColor> terrain, int nbColGrid, int nbLinesGrid, int numIte, int numCol);

    public:
        SdlWrapper(uint width, uint height);
        void init_window();
        void draw_terrain(std::vector<enumColor> terrain, int nbCol, int nbLines);
        void update_renderer();
        bool process_input();
        void destroy_window();
};

#endif