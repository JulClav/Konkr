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

        void draw_status_hud(
            std::shared_ptr<std::vector<std::unique_ptr<Box>>> detectBoxes, int8_t nbOfPlayer,
            std::shared_ptr<std::vector<std::shared_ptr<Player>>> players, int8_t currentPlayer
        );
        
        void draw_rounded_rect(int16_t px, int16_t py, int16_t width, int16_t height, int8_t radius, std::vector<uint8_t> color, int8_t alpha);
        
        std::unique_ptr<Box> draw_button(std::string nameTex, BoxName nameBox, bool insertOffset);

        void draw_pourcentage_bar(int8_t nbPlayers, std::unique_ptr<std::vector<float>> pourcentage);

        void draw_stat_shop_panels(
            const std::shared_ptr<std::vector<std::unique_ptr<Box>>>& detectBoxes,
            std::shared_ptr<Player> currentPlayer, int coinStock, int totalUpKeep
        );

        void draw_end_game(const std::shared_ptr<std::vector<std::unique_ptr<Box>>>& detectBoxes, std::shared_ptr<Player> winner, int numberOfTurn);

        std::unique_ptr<Box> draw_quit_button();

        void change_status(BoxName name){
            if(!(*_hudStatus)[name]->get_status_anim())
                (*_hudStatus)[name]->change_status();
        }

        void change_status_true(BoxName name){
            if(!(*_hudStatus)[name]->get_status_anim())
                (*_hudStatus)[name]->change_status_true();
        }

        i16Point get_size(BoxName name){
            return (*_hudStatus)[name]->get_current_pos();
        }

        i16Point get_center_icon(){return _centerIcon;}

        bool get_anim(BoxName name){
            return (*_hudStatus)[name]->get_status_anim();
        }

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

        void draw_shop_items(
            const std::shared_ptr<std::vector<std::unique_ptr<Box>>>& detectBoxes, int coinStock
        );

        void draw_city_stats(std::shared_ptr<Player> currentPlayer, int coinStock, int totalUpKeep);

        void draw_status_text(std::shared_ptr<Player> currPlayer, int8_t idCurrentPlayer, int16_t topLeftX, int16_t topLeftY, int16_t width, int height);
};

#endif