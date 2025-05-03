#ifndef HUD_HELPER_HPP
#define HUD_HELPER_HPP

#include <SDL.h>
#include <SDL2_gfxPrimitives.h>
#include <SDL2/SDL_image.h>
#include <unordered_map>
#include <filesystem>
#include <stack>
#include <list>

#include "TextureHelper.hpp"
#include "globalInclude.hpp"
#include "PlayerHelper.hpp"
#include "FontHershey.hpp"
#include "Huds.hpp"
#include "PlayerHelper.hpp"

#define __SHOP_SPACE_BETWEEN_UNIT 10
#define __SHOP_ALPHA_UNAVAILABLE_UNIT 50

/// @brief Data of a shopping unit
typedef struct st_shopTexData{
    std::string texName;
    uint8_t alpha;
    BoxName boxName;
    i16Point offset;
    int cost;
} ShopTexData;


/// @brief Helper of the SdlWrapper to draw HUDs
class HudHelper{
    public:
        HudHelper(
            std::shared_ptr<SDL_Renderer> renderer,
            std::shared_ptr<std::map<enum ColorEnum,std::vector<uint8_t>>> colorsUtils, 
            std::shared_ptr<TextureHelper> texHelper,
            std::shared_ptr<FontHershey> fontHelper,
            int8_t nbOfPlayer,
            uint widthW, uint heightW
        );
        ~HudHelper() = default;

        /// @brief Draw the status animated hud
        /// @param detectBoxes Vector where we will add a detection box for the close button 
        /// @param nbOfPlayer Number of players of the game
        /// @param players Players
        /// @param currentPlayer Id of the current player
        void draw_status_hud(
            std::shared_ptr<std::vector<std::unique_ptr<Box>>> detectBoxes, int8_t nbOfPlayer,
            std::shared_ptr<std::vector<std::shared_ptr<Player>>> players, int8_t currentPlayer
        );
        
        void draw_rounded_rect(int16_t px, int16_t py, int16_t width, int16_t height, int8_t radius, std::vector<uint8_t> color, int8_t alpha);
        
        std::unique_ptr<Box> draw_button(std::string nameTex, BoxName nameBox, bool insertOffset);

        /// @brief Draw the pourcentage bar
        /// @param nbPlayers Number of players
        /// @param pourcentage Pourcentage links to each players
        void draw_pourcentage_bar(int8_t nbPlayers, std::unique_ptr<std::vector<float>> pourcentage);

        /// @brief Draw the landscape stat and shopping panel
        /// @param detectBoxes Vector where we will add a detection box for the close button 
        /// @param currentPlayer Current player structure
        /// @param coinStock Stock of the current landscape
        /// @param totalUpKeep Upkeep need by the units on the current landscape
        void draw_stat_shop_panels(
            const std::shared_ptr<std::vector<std::unique_ptr<Box>>>& detectBoxes,
            std::shared_ptr<Player> currentPlayer, int coinStock, int totalUpKeep
        );

        /// @brief Draw the layout for the end game
        /// @param detectBoxes Vector where we will add a detection box
        /// @param winner Winner of the game, can be null
        /// @param numberOfTurn Number of turn the player won the game
        void draw_end_game(const std::shared_ptr<std::vector<std::unique_ptr<Box>>>& detectBoxes, std::shared_ptr<Player> winner, int numberOfTurn);

        /// @brief Draw the quit button
        /// @return A detection box
        std::unique_ptr<Box> draw_quit_button();

        /// @brief inverse status of the given HUD
        /// @param name HUD name
        void change_status(BoxName name){
            if(!(*_hudStatus)[name]->get_status_anim())
                (*_hudStatus)[name]->change_status();
        }

        /// @brief Change status to true of the given HUD
        /// @param name HUD name
        void change_status_true(BoxName name){
            if(!(*_hudStatus)[name]->get_status_anim())
                (*_hudStatus)[name]->change_status_true();
        }

        /// @brief Cet the size of a HUD
        /// @param name HUD name
        i16Point get_size(BoxName name){
            return (*_hudStatus)[name]->get_current_pos();
        }

        i16Point get_center_icon(){return _centerIcon;}

        /// @brief Get the animated status of a HUD
        /// @param name HUD name
        /// @return If the HUD is in action
        bool get_anim(BoxName name){
            return (*_hudStatus)[name]->get_status_anim();
        }

        /// @brief Update opponent city status informations
        /// @param cityTile City tile
        /// @param cityGold Gold of the clicked city
        /// @param landGold Total gold of the land where the city is (!= cityGold only if we have at least 2 cities)
        /// @param sizeConnectedLand Size of the number of connected tiles at the city
        /// @param nbBanditOnLand Number of bandit on the land of the clicked city
        /// @param totalUpkeep Combines upkeep of all units on the land
        void set_tuple_data_city(shrTile cityTile, uint16_t cityGold, int landGold, std::size_t sizeConnectedLand, int nbBanditOnLand, int totalUpkeep){
            _tupleOppStatusCityData = std::make_tuple(cityTile, cityGold, landGold, sizeConnectedLand, nbBanditOnLand, totalUpkeep);
        }

        /// @brief Reset the data in _tupleOppStatusCityData
        void reset_tuple_data_city(){
            if(std::get<0>(_tupleOppStatusCityData) != nullptr)
                _tupleOppStatusCityData = std::make_tuple(nullptr, 0, 0, 0, 0, 0);
        }

        /// @brief Draw an hud to display city data (only to use on opponent city of the current player)
        void draw_other_city_status(int16_t yRayHexagon);

    private:
        std::shared_ptr<std::map<enum ColorEnum,std::vector<uint8_t>>> _colorsUtils;
        std::shared_ptr<TextureHelper> _texHelper;
        std::shared_ptr<FontHershey> _fontHelper;
        std::shared_ptr<SDL_Renderer> _renderer;

        std::unique_ptr<std::map<enum BoxName,std::unique_ptr<FakeHud>>> _hudStatus;

        uint8_t _radiusRoundedRect = 5;
        vect _blackBorder = {2,2};
        vect _brownBorder = {3,3};

        // Status bar
        vect _sizeHudStatusBar = {200,100};
        vect _sizeButtonStatusBar = {30,28};
        
        // Turn Button
        int _sizeFactorTurnButton = 1;

        // Pourcentage Bar
        i16Point _sizePourcentageBar = {450,20};
        i16Point _centerPourcentageBar;

        // Icon + map name
        i16Point _centerIcon = {40,40};

        // City stat
        i16Point _sizeCityStat = {static_cast<int16_t>(_sizePourcentageBar.x-100),100};
        i16Point _centerCityStat;

        // Shop
        i16Point _sizeShop = {_sizeCityStat.x,static_cast<int16_t>(_sizeCityStat.y+60)};
        i16Point _centerShop;

        // End game
        i16Point _sizeEndGame = {400, 250};
        i16Point _centerEndGame;

        /// @brief Draw all shopping units
        /// @param detectBoxes Vector where we will add detection boxes
        /// @param coinStock Stock of the current landscape 
        void draw_shop_items(
            const std::shared_ptr<std::vector<std::unique_ptr<Box>>>& detectBoxes, int coinStock
        );

        // Status opponent city
        i16Point _sizeOppStatusCity = {80, 40};
        std::tuple<shrTile, uint16_t, int, std::size_t, int, int> _tupleOppStatusCityData = std::make_tuple(nullptr, 0, 0, 0, 0, 0);

        /// @brief Draw stat of the city
        /// @param currentPlayer Current player structure
        /// @param coinStock Stock of the current landscape
        /// @param totalUpKeep Upkeep of the current landscape
        void draw_city_stats(std::shared_ptr<Player> currentPlayer, int coinStock, int totalUpKeep);


        /// @brief Draw the status hud text
        /// @param currPlayer A player
        /// @param idCurrentPlayer Id of the current player of the game
        /// @param topLeftX Position X
        /// @param topLeftY Position Y
        /// @param width
        /// @param height
        void draw_status_text(std::shared_ptr<Player> currPlayer, int8_t idCurrentPlayer, int16_t topLeftX, int16_t topLeftY, int16_t width, int height);
};

#endif