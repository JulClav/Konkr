#ifndef SDL_WRAPPER_HPP
#define SDL_WRAPPER_HPP

#include <SDL.h>
#include <SDL2_gfxPrimitives.h>
#include <SDL2/SDL_image.h>

#include "FontHershey.hpp"
#include "HudHelper.hpp"
#include "Tile.hpp"
#include "PlayerHelper.hpp"

#define __DARKENRATIO 0.8
#define __ANIM_UNITS_MAX_OFFSET_GENTLE 10
#define __ANIM_UNITS_MAX_OFFSET 6
#define __ANIM_UNITS_STEP 3
#define __ANIM_UNITS_STEP_GENTLE 1
#define __ANIM_UNITS_CLOCK_UPDATE 6

/// @brief A structure that contains all elements that a SDL2 inputs wrapper should return
typedef struct rtn_inputs{
    /// @brief If the game loop is stopped
    bool gameLoopRun;
    /// @brief Coordinates of a click
    iPoint click;

    bool newTurn;
    bool rewind;
} RtnInputs;


enum DrawType{
    DRAW_BACK,
    DRAW_NORMAL,
    DRAW_BORDER_W,
    DRAW_BORDER_B,
    DRAW_HIGHLIGHT
};

enum DrawTypeLocation{
    DRAW_FLAT,
    DRAW_PERSPECTIVE
};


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
        std::shared_ptr<std::map<enum ColorEnum,std::vector<uint8_t>>> _colorsUtils;

        std::shared_ptr<TextureHelper> _texHelper = std::make_shared<TextureHelper>();;
        std::unique_ptr<HudHelper> _hudHelper = nullptr;
        std::unique_ptr<FontHershey> _fontHelper = std::make_unique<FontHershey>();

        /// @brief Max ray of a hexagon (in width, height is √3/2)
        int16_t _maxZoomRayHexagon = 60.f;
        /// @brief Min ray of a hexagon (in width, height is √3/2)
        int16_t _minZoomRayHexagon = 35.f;
        /// @brief Current ray of a hexagon (in width, height is √3/2)
        int16_t _rayHexagon = 50.f;
        /// @brief Step of incrementation of the zoom
        int16_t _rayStep = 5.f;
        /// @brief Radius of the arc between the 6 points of a hexagon (tile)
        float _radiusHalfCircle = 0.35f;

        int _animClock = -1;

        /// @brief Draw a hexagone from a vector of vertex
        /// @param vertices A vector of vertex, shape of the hexagon
        /// @param color Color RGB [0,255]
        /// @param alpha Alpha [0,255]
        void draw_poly_vertices(std::unique_ptr<i16PointVector> vertices, std::vector<uint8_t> color, uint8_t alpha);

        /// @brief Construct an interpolation from two points p1 p2 and a third between each with a displacement orthogonal at the vector from p1 to p2
        /// @param p1 i16Point, origin
        /// @param p2 i16Point, final
        /// @param vertices The interpolated vertices are push back in this vector of i16Point.
        /// @param factorVect Factor of the displacement of the half vertex computed between p1 and p2
        void construct_interpolation(i16Point p1, i16Point p2, std::unique_ptr<i16PointVector>& vertices, float factorVect);

        void draw_units(std::shared_ptr<Unit> unit, i16Point centroid, bool turnBandit);

        std::unique_ptr<i16PointVector> compute_vertices(
            std::unique_ptr<vecShrTile> neighbours, bool drawBackground, ColorEnum color,
            i16Point centroid, std::unique_ptr<i16PointVector> verticesConstruct
        );

    public:
        /// @brief Constructor of the class SdlWrapper
        /// @param width Width of the window that will be create by the wrapper
        /// @param height Height of the window that will be create by the wrapper
        SdlWrapper(uint width, uint height, int8_t nbOfPlayer);

        /// @brief Destructor of the class
        ~SdlWrapper(){destroy_window();}

        /// @brief Init and create a window of the size (_widthScreen,_heightScreen) center at the viewport
        void init_window();

        /// @brief Clear the renderer with a color in parameter
        /// @param color An enumeration of ColorEnum that refers to a RGB color
        void clear_renderer(ColorEnum color){
            // Draw the ocean in the background
            SDL_SetRenderDrawColor(_renderer,(*_colorsUtils)[color][0],(*_colorsUtils)[color][1],(*_colorsUtils)[color][2],255);
            SDL_RenderClear(_renderer);
            _animClock = (_animClock+1)%__ANIM_UNITS_CLOCK_UPDATE;
            //std::cout << _animClock << std::endl;
        }

        void draw_poly(shrTile tile, DrawType drawType, DrawTypeLocation location, std::unique_ptr<vecShrTile> neighbours);

        void write_with_hershey_font(i16Point center, bool isCoordTheCenter, std::string message, float sizeFactor, int thickness, ColorEnum color, uint8_t alpha);

        std::shared_ptr<std::vector<std::unique_ptr<Box>>> draw_huds(
            int8_t nbPlayers, std::shared_ptr<std::vector<std::shared_ptr<Player>>> players, long int numTurn,
            std::unique_ptr<std::vector<float>> pourcentage, std::string mapName
        );

        /// @brief Update the renderer
        void update_renderer(){SDL_RenderPresent(_renderer);}

        /// @brief Processing user inputs
        /// @param boxDetection A ptr to a vector of box to check each if a click is inside one
        /// @return A RtnInputs structure
        RtnInputs process_input(std::unique_ptr<std::vector<std::unique_ptr<Box>>> boxDetection);


        /// @brief Getter of the _rayHexagon attribut
        /// @return The ray of an hexagon draw in the SDL2 window
        int16_t get_ray_hexa();

        /// @brief Getter of the _screenWidth attribut
        /// @return Width of the SDL2 window
        uint get_screen_width();

        /// @brief Getter of the _screenHeight attribut
        /// @return Height of the SDL2 window
        uint get_screen_height();

        /// @brief Destroy _window SDL2
        void destroy_window();
};

#endif