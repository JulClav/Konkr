#ifndef SDL_WRAPPER_HPP
#define SDL_WRAPPER_HPP

#include <SDL.h>
#include <SDL2_gfxPrimitives.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL.h> 

#include "FontHershey.hpp"
#include "HudHelper.hpp"
#include "PlayerHelper.hpp"
#include "PolyHelper.hpp"

#define __DARKENRATIO 0.8

/// @brief Enumeration of the states of the status animated hud
enum CityStatStatus{
    CLOSE,
    NEED_TO_OPEN,
    NEED_TO_CLOSE,
    OPEN
};


/// @brief Structure that represent a unit that is drag and drop from the shop or from a existant tile
typedef struct rtn_dragDropUnit{
    std::string texName;
    int cost;
    shrTile tile;
} ShoppingUnit;


/// @brief A wrapper of a SDL2 application
class SdlWrapper{
    private:
        /// @brief Current window of the game
        std::shared_ptr<SDL_Window> _window;
        /// @brief Renderer associate to _window
        std::shared_ptr<SDL_Renderer> _renderer;
        /// @brief Screen width and screen height
        uint _screenWidth, _screenHeight;
        /// @brief Map that take in input a ColorEnum and return a RGB [0,255] vector
        std::shared_ptr<std::map<enum ColorEnum,std::vector<uint8_t>>> _colorsUtils;

        std::shared_ptr<TextureHelper> _texHelper;
        std::unique_ptr<HudHelper> _hudHelper = nullptr;
        std::shared_ptr<FontHershey> _fontHelper = std::make_shared<FontHershey>();
        std::unique_ptr<PolyHelper> _polyHelper = nullptr;
        CityStatStatus _cityStatAlreadyDisplay = CLOSE;

        /// @brief Max ray of a hexagon (in width, height is √3/2)
        int16_t _maxZoomRayHexagon = 60;
        /// @brief Min ray of a hexagon (in width, height is √3/2)
        int16_t _minZoomRayHexagon = 35;
        /// @brief Current ray of a hexagon (in width, height is √3/2)
        std::shared_ptr<int16_t> _rayHexagon = std::make_shared<int16_t>();
        /// @brief Step of incrementation of the zoom
        int16_t _rayStep = 5;

        std::shared_ptr<int> _animClock = std::make_shared<int>();

    public:
        /// @brief Constructor of the class SdlWrapper
        /// @param width Width of the window that will be create by the wrapper
        /// @param height Height of the window that will be create by the wrapper
        SdlWrapper(uint width, uint height);

        /// @brief Destructor of the class
        ~SdlWrapper(){destroy_window();}

        /// @brief Init and create a window of the size (_widthScreen,_heightScreen) center at the viewport
        void init_window(int8_t nbOfPlayer);

        /// @brief Clear the renderer with a color in parameter
        /// @param color An enumeration of ColorEnum that refers to a RGB color
        void clear_renderer(ColorEnum color){
            // Draw the ocean in the background
            SDL_SetRenderDrawColor(_renderer.get(),(*_colorsUtils)[color][0],(*_colorsUtils)[color][1],(*_colorsUtils)[color][2],255);
            SDL_RenderClear(_renderer.get());
            (*_animClock) = ((*_animClock)+1)%__ANIM_UNITS_CLOCK_UPDATE;
            //std::cout << (*_animClock) << std::endl;
        }

        /// @brief Go see the documentation of PolyHelper::draw_poly
        void draw_poly(shrTile tile, DrawType drawType, DrawTypeLocation location,
            std::unique_ptr<vecShrTile> neighbours, bool strongholdNeighbour,
            std::optional<std::shared_ptr<ShoppingUnit>> optionalShoppingUnit = std::nullopt,
            std::optional<int8_t> optionatStrongestNeighbour = std::nullopt
        ){
            if(_polyHelper != nullptr){
                int8_t strength = INT8_MAX;
                int8_t strongestStrength = 0;
                if(optionalShoppingUnit.has_value() && optionatStrongestNeighbour.has_value())
                    if(optionalShoppingUnit.value()->texName != ""){
                        strength = name_to_strength(optionalShoppingUnit.value()->texName);
                        strongestStrength = optionatStrongestNeighbour.value();
                    }

                _polyHelper->draw_poly(tile, drawType, location, std::move(neighbours), strongholdNeighbour, strength, strongestStrength);
            }
        }

        /// @brief Update opponent city status informations (Use the same name method defines in HudHelper)
        /// @param cityTile City tile
        /// @param cityGold Gold of the clicked city
        /// @param landGold Total gold of the land where the city is (!= cityGold only if we have at least 2 cities)
        /// @param sizeConnectedLand Size of the number of connected tiles at the city
        /// @param nbBanditOnLand Number of bandit on the land of the clicked city
        /// @param totalUpkeep Combines upkeep of all units on the land
        void set_tuple_data_city(shrTile cityTile, uint16_t cityGold, int landGold, std::size_t sizeConnectedLand, int nbBanditOnLand, int totalUpkeep){
            _hudHelper->set_tuple_data_city(cityTile, cityGold, landGold, sizeConnectedLand, nbBanditOnLand, totalUpkeep);
        }

        /// @brief Reset the data in _tupleOppStatusCityData (Use the same name method defines in HudHelper)
        void reset_tuple_data_city(){
            _hudHelper->reset_tuple_data_city();
        }


        /// @brief Call all method that draw an hud
        /// @param playerHelper Helper for the players structure
        /// @param pourcentage Vector of the different pourcentage that each players own
        /// @param mapName Name of the map
        /// @param drawStatHud Define if the status hud is open
        /// @param coinStock Stock of the current landscape selected of the current player
        /// @param totalUpKeep Upkeep needed of the current landscape selected of the current player
        /// @param winner Winner of the game, can be nullptr if the game isn't finished yet
        /// @return A vector of box that represent box for click detection
        std::shared_ptr<std::vector<std::unique_ptr<Box>>> draw_huds(
            std::shared_ptr<PlayerHelper> playerHelper, std::unique_ptr<std::vector<float>> pourcentage, std::string mapName,
            bool drawStatHud, int coinStock, int totalUpKeep, std::shared_ptr<Player> winner
        );

        /// @brief Draw the drag drop unit
        /// @param shoppingUnit A structure that contains all informations needed
        /// @param mousePos Position of the mouse
        /// @return Cost of the drag drop unit
        int draw_drag_drop_unit(std::shared_ptr<ShoppingUnit> shoppingUnit, iPoint mousePos){
            if(shoppingUnit->texName != ""){
                float factorSize = (shoppingUnit->cost)?1.f:0.8f;
                
                _texHelper->display_texture(
                    shoppingUnit->texName,
                    (i16Point){
                        static_cast<int16_t>(mousePos.x),
                        static_cast<int16_t>(mousePos.y - (_texHelper->get_size_texture(shoppingUnit->texName).y/3))
                    },
                    {0.f, 0.f},
                    factorSize, factorSize,
                    false,
                    0.f
                );
                
                return shoppingUnit->cost;
            };

            return 0;
        }

        /// @brief Update the renderer
        void update_renderer(){SDL_RenderPresent(_renderer.get());}

        /// @brief Process all SDL user inputs
        /// @param boxDetection A vector of boxes for click detection
        /// @param shoppingUnit Drag and drop unit 
        /// @param currentGold Ggold of the current landscape of the current player
        /// @return A tuple of
        /// - finishLoopGame
        /// - Mouse click
        /// - Mouse position
        /// - Click on new turn button
        /// - Click on the rewind button
        std::tuple<bool, iPoint, iPoint, bool, bool> process_input(
            std::unique_ptr<std::vector<std::unique_ptr<Box>>> boxDetection,
            std::shared_ptr<ShoppingUnit> shoppingUnit, int currentGold
        );


        /// @brief Getter of the _rayHexagon attribut
        /// @return The ray of an hexagon draw in the SDL2 window
        int16_t get_ray_hexa();

        /// @brief Getter of the _screenWidth attribut
        /// @return Width of the SDL2 window
        uint get_screen_width();

        /// @brief Getter of the _screenHeight attribut
        /// @return Height of the SDL2 window
        uint get_screen_height();

        void set_city_stat_open(){
            if(_cityStatAlreadyDisplay != OPEN) 
                _cityStatAlreadyDisplay = NEED_TO_OPEN;
        };

        void set_city_stat_close(){
            if(_cityStatAlreadyDisplay != CLOSE)
                _cityStatAlreadyDisplay = NEED_TO_CLOSE;
        }

        /// @brief Destroy _window SDL2
        void destroy_window();
};

#endif