#ifndef SDL_WRAPPER_H
#define SDL_WRAPPER_H

#include <SDL.h>
#include <SDL2_gfxPrimitives.h>
#include "globalInclude.h"
#include "Tile.h"

/// @brief A wrapper of a SDL2 application
class SdlWrapper{
    private:
        /// @brief Current window of the game
        SDL_Window* _window;
        /// @brief Renderer associate to _window
        SDL_Renderer* _renderer;
        /// @brief Screen width and screen height
        uint _screenWidth, _screenHeight;
        /// @brief Map that take in input a ColorEnum and return a RGB [0,255] vector
        std::map<enum ColorEnum,std::vector<uint8_t>> _colorsUtils;

        /// @brief Max ray of a hexagon (in width, height is √3/2)
        int16_t _maxZoomRayHexagon = 100.f;
        /// @brief Min ray of a hexagon (in width, height is √3/2)
        int16_t _minZoomRayHexagon = 20.f;
        /// @brief Current ray of a hexagon (in width, height is √3/2)
        int16_t _rayHexagon = 50.f;
        /// @brief Step of incrementation of the zoom
        int16_t _rayStep = 5.f;
        /// @brief Radius of the arc between the 6 points of a hexagon (tile)
        float _radiusHalfCircle = 0.2f;


        /// @brief Draw a hexagone from a vector of vertex
        /// @param vertices A vector of vertex, shape of the hexagon
        /// @param color Color RGB [0,255]
        /// @param alpha Alpha [0,255]
        void draw_poly_vertices(std::vector<Point<int16_t>> vertices, std::vector<uint8_t> color, uint8_t alpha);

        /// @brief Draw a hexagon with the centroid at (xCenter,yCenter)
        /// @param xCenter X coordinate of the centroid of the hexagon (the origin (0,0) is in the top left of the window)
        /// @param yCenter Y coordinate of the centroid of the hexagon (the origin (0,0) is in the top left of the window)
        /// @param color ColorEnum value that refer to a color in the game
        /// @param alpha Alpha [0,255]
        /// @param neighbours Vector of the 6 neighbours of the hexagon
        /// @param drawBackground Boolean : true if we drawing the background for the hexagon, false otherwise
        void draw_poly(int16_t xCenter, int16_t yCenter, ColorEnum color, uint8_t alpha, std::vector<Tile> neighbours, bool drawBackground);

        /// @brief Construct an interpolation from two points p1 p2 and a third between each with a displacement orthogonal at the vector from p1 to p2
        /// @param p1 Point<int16_t>, origin
        /// @param p2 Point<int16_t>, final
        /// @param vertices The interpolated vertices are push back in this vector of Point<int16_t>.
        /// @param factorVect
        void construct_interpolation(Point<int16_t> p1, Point<int16_t> p2, std::vector<Point<int16_t>>& vertices, float factorVect);

        /// @brief Compute and return the 6 neighbours of a hexagon
        /// @param terrain Grid of the hexagons
        /// @param nbColGrid Number of columns of the grid
        /// @param nbLinesGrid Number of lines of the grid
        /// @param numCol Index of the hexagone in the grid
        /// @param numLines Index of the hexagon in the grid
        /// @return A vector of neighbours hexagon
        std::vector<Tile> get_6_neighbours(std::vector<Tile> terrain, int nbColGrid, int nbLinesGrid, int numCol, int numLines);

    public:
        /// @brief Constructor of the class SdlWrapper
        /// @param width Width of the window that will be create by the wrapper
        /// @param height Height of the window that will be create by the wrapper
        SdlWrapper(uint width, uint height);

        /// @brief Destructor of the class
        ~SdlWrapper();

        /// @brief Init and create a window of the size (_widthScreen,_heightScreen) center at the viewport
        void init_window();

        /// @brief Draw the ocean in the background
        void draw_ocean();

        /// @brief Draw in _window the terrain that represent a grid of hexagons
        /// @param terrain Vector of hexagons
        /// @param nbCol Number of columns of the grid
        /// @param nbLines Number of lines of the grid
        /// @param drawBackground Boolean : true if we drawing the background for the hexagon, false otherwise
        /// @param index
        void draw_terrain(std::vector<Tile> terrain, int nbCol, int nbLines, bool drawBackground, int index);

        /// @brief Update the renderer
        void update_renderer();

        /// @brief Processing user inputs
        /// @return 
        RtnInputs process_input();

        int16_t get_ray_hexa();

        uint get_screen_width();

        uint get_screen_height();

        /// @brief Destroy _window SDL2
        void destroy_window();
};

#endif