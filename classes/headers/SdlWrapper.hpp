#ifndef SDL_WRAPPER_H
#define SDL_WRAPPER_H

#include <SDL.h>
#include <SDL2_gfxPrimitives.h>
#include <SDL2/SDL_image.h>
#include <unordered_map>
#include "globalInclude.hpp"
#include "Tile.hpp"
#include "PlayerHelper.hpp"

/// @brief A structure that contains all elements that a SDL2 inputs wrapper should return
typedef struct rtn_inputs{
    /// @brief If the game loop is stopped
    bool gameLoopRun;
    /// @brief Coordinates of a click
    iPoint click;
} RtnInputs;


enum BoxName{
    CLOSE_STATUS_BAR,
    OPEN_STATUS_BAR,
    TURN_BUTTON
};

typedef struct rtn_box{
    vectori16Point coords;
    BoxName name;
} Box;


enum TileType{
    TILE_NORMAL,
    TILE_HIGHLIGHT,
    TILE_SHRINK,
    TILE_BACKGROUND,
    TILE_BORDER,
    TILE_BACK_BORDER
};

class TextureHelper{
    public:
        TextureHelper(){}
        ~TextureHelper() = default;
        
        void load_all(SDL_Renderer* renderer);
        void free_all();
        void display_texture(SDL_Renderer* renderer, std::string tex_key, 
            i16Point center, vec2_t<float> offset, float wFactor, float hFactor, 
            bool affectedByZoom, float zoomFactor
        );
        void increase_zoom(int16_t step){_zoom += step;}
        void decrease_zoom(int16_t step){_zoom -= step;}

    private:
        std::string _assetsPath = "assets/";
        std::unordered_map<std::string, SDL_Texture*> _texturesLoader;
        int16_t _zoom = 0;

        void load_texture(SDL_Renderer* renderer, std::string id, std::string filename);
        SDL_Texture* get_texture(std::string id){return _texturesLoader[id];}
};

class HudDrawer{
    public:
        HudDrawer(std::shared_ptr<std::map<enum ColorEnum,std::vector<uint8_t>>> colorsUtils, std::shared_ptr<TextureHelper> texHelper):
            _colorsUtils {colorsUtils},
            _texHelper {texHelper}
        {};
        ~HudDrawer() = default;

        std::unique_ptr<Box> draw_status_hud(SDL_Renderer* renderer, int8_t nbOfPlayer, std::shared_ptr<std::vector<std::shared_ptr<Player>>> players);
        void draw_rounded_rect(SDL_Renderer* renderer, int16_t px, int16_t py, int16_t width, int16_t height, int8_t radius, std::vector<uint8_t> color, int8_t alpha);

    private:
        std::shared_ptr<std::map<enum ColorEnum,std::vector<uint8_t>>> _colorsUtils;
        std::shared_ptr<TextureHelper> _texHelper;

        vect _blackBorder = {2,2};
        vect _brownBorder = {3,3};
        vect _sizeHud = {200,100};
        vect _sizeButton = {30,28};
        uint8_t _radiusRoundedRect = 5;
        i16Point _posHuds = {static_cast<int16_t>(-_blackBorder.x-_brownBorder.x-_radiusRoundedRect),100};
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

        std::shared_ptr<TextureHelper> _texHelper;
        std::unique_ptr<HudDrawer> _hudHelper;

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
        void draw_poly_vertices(std::unique_ptr<vectori16Point> vertices, std::vector<uint8_t> color, uint8_t alpha);

        /// @brief Construct an interpolation from two points p1 p2 and a third between each with a displacement orthogonal at the vector from p1 to p2
        /// @param p1 i16Point, origin
        /// @param p2 i16Point, final
        /// @param vertices The interpolated vertices are push back in this vector of i16Point.
        /// @param factorVect Factor of the displacement of the half vertex computed between p1 and p2
        void construct_interpolation(i16Point p1, i16Point p2, std::unique_ptr<vectori16Point>& vertices, float factorVect);

        void draw_tile_object(std::shared_ptr<Unit> unit, i16Point centroid);

    public:
        /// @brief Constructor of the class SdlWrapper
        /// @param width Width of the window that will be create by the wrapper
        /// @param height Height of the window that will be create by the wrapper
        SdlWrapper(uint width, uint height);

        /// @brief Destructor of the class
        ~SdlWrapper();

        /// @brief Init and create a window of the size (_widthScreen,_heightScreen) center at the viewport
        void init_window();

        /// @brief Clear the renderer with a color in parameter
        /// @param color An enumeration of ColorEnum that refers to a RGB color
        void clear_renderer(ColorEnum color);

        /// @brief Draw a hexagon with the centroid at (xCenter,yCenter)
        /// @param centroid XY coordinate of the centroid of the hexagon (the origin (0,0) is in the top left of the window)
        /// @param color ColorEnum value that refer to a color in the game
        /// @param alpha Alpha [0,255]
        /// @param neighbours Pointer to a vector of shared pointers to the 6-neighbourhoods
        /// @param tileType
        /// @param unit
        void draw_poly(i16Point centroid, ColorEnum color, uint8_t alpha, std::unique_ptr<vecShrTile> neighbours, TileType tileType, std::shared_ptr<Unit> unit);

        std::unique_ptr<Box> draw_turn_status_bar(int8_t nbOfPlayer, std::shared_ptr<std::vector<std::shared_ptr<Player>>> players){
            return _hudHelper->draw_status_hud(_renderer,nbOfPlayer,players);
        };

        /// @brief Update the renderer
        void update_renderer();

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