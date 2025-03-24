#ifndef SDL_WRAPPER_H
#define SDL_WRAPPER_H

#include <SDL.h>
#include <SDL2_gfxPrimitives.h>
#include "globalInclude.h"

/// @brief A structure representing a 2D vertex 
typedef struct st_vertex {
    /// @brief X coordinate
    Sint16 x;
    /// @brief Y coordinate
    Sint16 y;
} Vertex;

/// @brief A wrapper of a SDL2 application
class SdlWrapper{
    private:
        /// @brief Current window of the game
        SDL_Window* _window;
        /// @brief Renderer associate to _window
        SDL_Renderer* _renderer;
        /// @brief Screen width and screen height
        uint _screenWidth, _screenHeight;
        /// @brief Map that take in input a enumColor and return a RGB [0,255] vector
        std::map<enum enumColor,std::vector<uint8_t>> _colorsUtils;

        /// @brief Max ray of a hexagon (in width, height is √3/2)
        Sint16 _maxZoomRayHexagon = 100.f;
        /// @brief Min ray of a hexagon (in width, height is √3/2)
        Sint16 _minZoomRayHexagon = 20.f;
        /// @brief Current ray of a hexagon (in width, height is √3/2)
        Sint16 _rayHexagon = 50.f;
        /// @brief 
        Sint16 _offsetFactorYBackground = 20.f;
        /// @brief Step of incrementation of the zoom
        Sint16 _rayStep = 5.f;
        /// @brief Radius of the arc between the 6 points of a hexagon (tile)
        float _radiusHalfCircle = 0.25f;

        /// @brief Draw a hexagone from a vector of vertex
        /// @param vertices A vector of vertex, shape of the hexagon
        /// @param color Color RGB [0,255]
        /// @param alpha Alpha [0,255]
        void draw_poly_vertices(std::vector<Vertex> vertices, std::vector<uint8_t> color, uint8_t alpha);

        /// @brief Draw a hexagon with the centroid at (xCenter,yCenter)
        /// @param xCenter X coordinate of the centroid of the hexagon (the origin (0,0) is in the top left of the window)
        /// @param yCenter Y coordinate of the centroid of the hexagon (the origin (0,0) is in the top left of the window)
        /// @param color Color RGB [0,255]
        /// @param alpha Alpha [0,255]
        /// @param neighbors Vector of the 6 neighbors of the hexagon
        /// @param drawBackground Boolean : true if we drawing the background for the hexagon, false otherwise
        void draw_poly(Sint16 xCenter, Sint16 yCenter, std::vector<uint8_t> color, uint8_t alpha, std::vector<enumColor> neighbors, bool drawBackground);

        /// @brief Construct an interpolation from two points p1 p2 and a third between each with a displacement orthogonal at the vector from p1 to p2
        /// @param p1 Vertex, origin
        /// @param p2 Vertex, final
        /// @param vertices The interpolated vertices are push back in this vector of Vertex.
        void construct_interpolation(Vertex p1, Vertex p2, std::vector<Vertex>& vertices);

        /// @brief Compute and return the 6 neighbors of a hexagon
        /// @param terrain Grid of the hexagons
        /// @param nbColGrid Number of columns of the grid
        /// @param nbLinesGrid Number of lines of the grid
        /// @param numCol Index of the hexagone in the grid
        /// @param numLines Index of the hexagon in the grid
        /// @return A vector of neighbors hexagon
        std::vector<enumColor> get_6_neighbors(std::vector<enumColor> terrain, int nbColGrid, int nbLinesGrid, int numCol, int numLines);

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
        void draw_terrain(std::vector<enumColor> terrain, int nbCol, int nbLines, bool drawBackground);

        /// @brief Update the renderer
        void update_renderer();

        /// @brief Processing user inputs
        /// @return run game loop ?
        bool process_input();

        /// @brief Destroy _window SDL2
        void destroy_window();
};

#endif