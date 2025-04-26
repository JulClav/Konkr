#ifndef HUD_HELPER_HPP
#define HUD_HELPER_HPP

#include <SDL.h>
#include <SDL2_gfxPrimitives.h>
#include <SDL2/SDL_image.h>
#include <unordered_map>
#include <filesystem>

#include "globalInclude.hpp"
#include "PlayerHelper.hpp"

#define __ANIM_SPEED 8


/////////////////////////////////////////////////////////////////////////
///////////////////////       TextureHelper       ///////////////////////
/////////////////////////////////////////////////////////////////////////

/// @brief Helper of the SdlWrapper class to storage and render image assets
class TextureHelper{
    public:
        TextureHelper(){}
        ~TextureHelper() = default;
        
        void load_all(SDL_Renderer* renderer);
        void free_all(){
            for(auto [id, tex] : _texturesLoader){
                SDL_DestroyTexture(tex);
            }
        }
        
        void display_texture(SDL_Renderer* renderer, std::string tex_key, 
            i16Point center, vec2_t<float> offset, float wFactor, float hFactor, 
            bool affectedByZoom, float zoomFactor
        );
        void increase_zoom(int16_t step){_zoom += step;}
        void decrease_zoom(int16_t step){_zoom -= step;}

        i16Point get_size_texture(std::string tex_key);

    private:
        std::string _assetsPath = "assets/";
        std::unordered_map<std::string, SDL_Texture*> _texturesLoader;
        int16_t _zoom = 0;

        void load_texture(SDL_Renderer* renderer, std::string id, std::string filename);
        SDL_Texture* get_texture(std::string id);
};

/////////////////////////////////////////////////////////////////////////
///////////////////////////       Huds       ////////////////////////////
/////////////////////////////////////////////////////////////////////////

enum BoxName{
    STATUS_BAR,
    TURN_BUTTON,
    REWIND_BUTTON,
    CITY_STAT,
    POURCENTAGE_BAR,
    CITY_SHOP,
    FAKE_LAST
};

typedef struct rtn_box{
    i16PointVector coords;
    BoxName name;
} Box;

enum Axis{
    X,
    Y
};

class Hud{
    public:
        Hud(bool statusOpenClose, i16Point topLeftPos)
        : _statusOpenClose(statusOpenClose),
        _topLeftPos(topLeftPos)
        {}
        ~Hud() = default;
        
        virtual i16Point get_current_pos(){return _topLeftPos;}
        virtual bool get_status_anim(){return false;}
        virtual bool get_status(){return _statusOpenClose;}
        virtual void change_status(){_statusOpenClose = !_statusOpenClose;}
        virtual void change_status_true(){_statusOpenClose = true;}

    protected:
        bool _statusOpenClose; // false -> close | true -> open
        i16Point _topLeftPos = {0,0};
};


class HudMoving : public Hud{
    public:
        HudMoving(bool statusOpenClose, bool statusAnimation, Axis axis, i16Point topLeftPosClose, i16Point size)
        : _size(size),
        _animAxis(axis),
        _statusAnim(statusAnimation),
        Hud(statusOpenClose, topLeftPosClose)
        {   
            if(_statusOpenClose)
                _currentPosMovingAxis = {_topLeftPos.x, _topLeftPos.y};
            else{
                switch(_animAxis){
                    case X:
                        _currentPosMovingAxis = {static_cast<int16_t>(_topLeftPos.x - _size.x), _topLeftPos.y};
                        break;
                    case Y:
                        _currentPosMovingAxis = {_topLeftPos.x, static_cast<int16_t>(_topLeftPos.y + _size.y)};
                        break;
                }
            }                
        }

        virtual i16Point get_current_pos() override;
        virtual bool get_status_anim() override {return _statusAnim;}
        virtual void change_status() override {
            _statusOpenClose = !_statusOpenClose;
            _statusAnim = true;
        }

        virtual void change_status_true(){_statusOpenClose = true; _statusAnim = true;}

    private:
        i16Point _size;
        Axis _animAxis;
        bool _statusAnim;
        i16Point _currentPosMovingAxis;
};


/// @brief Helper of the SdlWrapper to draw HUDs
class HudHelper{
    public:
        HudHelper(
            std::shared_ptr<std::map<enum ColorEnum,std::vector<uint8_t>>> colorsUtils, 
            std::shared_ptr<TextureHelper> texHelper, 
            int8_t nbOfPlayer,
            uint widthW, uint heightW
        );
        ~HudHelper() = default;

        std::unique_ptr<Box> draw_status_hud(SDL_Renderer* renderer, int8_t nbOfPlayer, std::shared_ptr<std::vector<std::shared_ptr<Player>>> players);
        void draw_rounded_rect(SDL_Renderer* renderer, int16_t px, int16_t py, int16_t width, int16_t height, int8_t radius, std::vector<uint8_t> color, int8_t alpha);
        std::unique_ptr<Box> draw_button(SDL_Renderer* renderer, std::string nameTex, BoxName nameBox, bool insertOffset);
        void draw_pourcentage_bar(SDL_Renderer* renderer, int8_t nbPlayers, std::unique_ptr<std::vector<float>> pourcentage);
        std::vector<std::unique_ptr<Box>> draw_city_stat(SDL_Renderer* renderer, std::shared_ptr<Player> currentPlayer);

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

    private:
        std::shared_ptr<std::map<enum ColorEnum,std::vector<uint8_t>>> _colorsUtils;
        std::shared_ptr<TextureHelper> _texHelper;
        std::unique_ptr<std::map<enum BoxName,std::unique_ptr<Hud>>> _hudStatus;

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
};

#endif