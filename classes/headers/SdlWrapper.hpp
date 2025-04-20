#ifndef SDL_WRAPPER_H
#define SDL_WRAPPER_H

#include <SDL.h>
#include <SDL2_gfxPrimitives.h>
#include <SDL2/SDL_image.h>

#include "FontHershey.hpp"
#include "HudHelper.hpp"
#include "Tile.hpp"
#include "PlayerHelper.hpp"

/// @brief A structure that contains all elements that a SDL2 inputs wrapper should return
typedef struct rtn_inputs{
    /// @brief If the game loop is stopped
    bool gameLoopRun;
    /// @brief Coordinates of a click
    iPoint click;

    bool newTurn;
} RtnInputs;


enum TileType{
    TILE_NORMAL,
    TILE_HIGHLIGHT,
    TILE_SHRINK,
    TILE_BACKGROUND,
    TILE_BORDER,
    TILE_BACK_BORDER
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

        void draw_tile_object(std::shared_ptr<Unit> unit, i16Point centroid);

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
        }

        /// @brief Draw a hexagon with the centroid at (xCenter,yCenter)
        /// @param centroid XY coordinate of the centroid of the hexagon (the origin (0,0) is in the top left of the window)
        /// @param color ColorEnum value that refer to a color in the game
        /// @param alpha Alpha [0,255]
        /// @param neighbours Pointer to a vector of shared pointers to the 6-neighbourhoods
        /// @param tileType
        /// @param unit
        void draw_poly(i16Point centroid, ColorEnum color, uint8_t alpha, std::unique_ptr<vecShrTile> neighbours, TileType tileType, std::shared_ptr<Unit> unit);

        std::unique_ptr<Box> draw_turn_status_bar(int8_t nbOfPlayer, std::shared_ptr<std::vector<std::shared_ptr<Player>>> players){
            return _hudHelper->draw_status_hud(_renderer, nbOfPlayer, players);
        };

        std::unique_ptr<Box> draw_turn_button(long int numTurn){
            if(_hudHelper != nullptr){
                i16Point topLeftTurnButton = _hudHelper->get_size(TURN_BUTTON);
                i16Point sizeButton = _texHelper->get_size_texture("button_next_turn");
                write_with_hershey_font(
                    (i16Point){static_cast<int16_t>(topLeftTurnButton.x+sizeButton.x/2),static_cast<int16_t>(topLeftTurnButton.y-20)},
                    "Turn "+std::to_string(numTurn+1),
                    0.6f,
                    2,
                    HUD_BLACK
                );
            }

            return _hudHelper->draw_turn_button(_renderer);
        }

        void write_with_hershey_font(i16Point center, std::string message, float sizeFactor, int thickness, ColorEnum color);

        void draw_pourcentage_bar(int8_t nbPlayers, std::unique_ptr<std::vector<float>> pourcentage){
            _hudHelper->draw_pourcentage_bar(_renderer, nbPlayers, std::move(pourcentage));
        }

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