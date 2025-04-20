#include "HudHelper.hpp"

/////////////////////////////////////////////////////////////////////////
////////////////////////       HudDrawer       //////////////////////////
/////////////////////////////////////////////////////////////////////////

HudDrawer::HudDrawer(std::shared_ptr<std::map<enum ColorEnum,std::vector<uint8_t>>> colorsUtils, std::shared_ptr<TextureHelper> texHelper, int8_t nbOfPlayer)
: _colorsUtils {colorsUtils},
_texHelper {texHelper}
{
    _hudStatus = std::make_unique<std::map<BoxName, std::unique_ptr<Hud>>>();

    for(int i=0; i!=FAKE_LAST; ++i){
        BoxName index = static_cast<BoxName>(i);

        switch(index){
            case STATUS_BAR:{
                i16Point topLeft =  {static_cast<int16_t>(-_blackBorder.x-_brownBorder.x-_radiusRoundedRect),100};
                i16Point size = {static_cast<int16_t>(_blackBorder.x + _brownBorder.x*2 + _sizeHud.x), static_cast<int16_t>(_blackBorder.y*2 + _brownBorder.y + (_sizeHud.y+_brownBorder.y)*nbOfPlayer)};

                (*_hudStatus)[index] = std::make_unique<HudMoving>(true, false, X, topLeft, size);
                break;
            }
            case CITY_STAT:{
                (*_hudStatus)[index] = std::make_unique<HudMoving>(false, false, Y, (i16Point){0,0}, (i16Point){0,0});
                break;
            }
            case TURN_BUTTON:
                (*_hudStatus)[index] = std::make_unique<Hud>(false, (i16Point){0,0});
                break;
            case REWIND_BUTTON:
                (*_hudStatus)[index] = std::make_unique<Hud>(false, (i16Point){0,0});
                break;
            default:{
                std::cerr << "HudDrawer::HudDrawer : switch on enum BoxName has failed." << std::endl;
                exit(1);
                break;
            }
        }
    }          
};

std::unique_ptr<Box> HudDrawer::draw_status_hud(SDL_Renderer* renderer, int8_t nbOfPlayer, std::shared_ptr<std::vector<std::shared_ptr<Player>>> players){
    int16_t widthB1  = _blackBorder.x + _brownBorder.x*2 + _sizeHud.x;
    int16_t heightB1 = _blackBorder.y*2 + _brownBorder.y + (_sizeHud.y+_brownBorder.y)*nbOfPlayer;
    i16Point topLeftPos = (*_hudStatus)[STATUS_BAR]->get_current_pos();
    int16_t pxB1 = topLeftPos.x;
    int16_t pyB1 = topLeftPos.y;

    int16_t widthB2  = widthB1 - _blackBorder.x;
    int16_t heightB2 = heightB1- _blackBorder.y*2;
    int16_t pxB2 = pxB1;
    int16_t pyB2 = pyB1 + _blackBorder.y;

    // Hud button
    int16_t pxButton = pxB1+widthB1-_radiusRoundedRect-_brownBorder.x-_blackBorder.x;
    int16_t widthButton1 = _blackBorder.x*2 + _brownBorder.x*2 + _sizeButton.x;
    int16_t heightButton1 = _blackBorder.y*2 + _brownBorder.y*2 + _sizeButton.y;
    int16_t widthButton2 = widthButton1 - _blackBorder.x;
    int16_t heightButton2 = heightButton1 - _blackBorder.y*2;
    int16_t widthButton3 = widthButton1 - _blackBorder.x - _brownBorder.x*2;
    int16_t heightButton3 = heightButton1 - _blackBorder.y*2 - _brownBorder.y*2;

    draw_rounded_rect(renderer, pxButton, pyB1, widthButton1, heightButton1, 5, (*_colorsUtils)[HUD_BLACK], 255);
    draw_rounded_rect(renderer, pxButton, pyB2, widthButton2, heightButton2, 5, (*_colorsUtils)[HUD_BORDER], 255);
    draw_rounded_rect(renderer, pxButton+_brownBorder.x, pyB2+_brownBorder.y, widthButton3, heightButton3, 5, (*_colorsUtils)[HUD_BACK_DARK], 255);

    _texHelper->display_texture(
        renderer, "cross", 
        {static_cast<int16_t>(pxButton+(widthButton2/2)+_brownBorder.y), static_cast<int16_t>(pyB2+(heightButton2/2))}, // Center
        {0,0},  // Offset
        1.f, 1.f, // width factor and height factor
        false, // Is it affected by zoom?
        0
    );

    // Hud background
    draw_rounded_rect(renderer, pxB1, pyB1, widthB1, heightB1, 5, (*_colorsUtils)[HUD_BLACK], 255);
    draw_rounded_rect(renderer, pxB2, pyB2, widthB2, heightB2, 5, (*_colorsUtils)[HUD_BORDER], 255);

    // Hud tab
    int16_t pxHud = pxB1+ _brownBorder.x;
    
    std::vector<uint8_t> color = (*_colorsUtils)[HUD_BACK_BRIGHT];

    for(int id=0; id<players->size(); ++id){
        int16_t pyHud = pyB1 + _blackBorder.y + id*(_sizeHud.y+_brownBorder.y) + _brownBorder.y;
        draw_rounded_rect(renderer, pxHud, pyHud, _sizeHud.x, _sizeHud.y, 5, color, 255);
    }

    std::unique_ptr<Box> detectZone = std::make_unique<Box>();
    detectZone->coords = {
        {static_cast<int16_t>(pxButton+_brownBorder.x), static_cast<int16_t>(pyB2+_brownBorder.y)}, 
        {static_cast<int16_t>(pxButton+_brownBorder.x+widthButton3), static_cast<int16_t>(pyB2+_brownBorder.y+heightButton3)}
    };
    detectZone->name = STATUS_BAR;
    return std::move(detectZone);
}

void HudDrawer::draw_rounded_rect(SDL_Renderer* renderer, int16_t px, int16_t py, int16_t width, int16_t height, int8_t radius, std::vector<uint8_t> color, int8_t alpha){
    roundedBoxRGBA(
        renderer,
        px, py, // x1 y1
        px+width, py+height, // x2 y2
        radius, // radius
        color[0],color[1],color[2],alpha
    );
}



/////////////////////////////////////////////////////////////////////////
////////////////////////       HudMoving       //////////////////////////
/////////////////////////////////////////////////////////////////////////

i16Point HudMoving::get_current_pos(){
    if(_statusAnim){
        int16_t stopValue = 0;
        int16_t newValue = 0;

        if(_statusOpenClose){ // Open
            switch(_animAxis){
                case X:
                    stopValue = _topLeftPos.x;
                    newValue = std::min(static_cast<int16_t>(_currentPosMovingAxis.x+__ANIM_SPEED), stopValue);
                    _currentPosMovingAxis.x = newValue;
                    break;
                case Y:
                    stopValue = _topLeftPos.y;
                    newValue = std::min(static_cast<int16_t>(_currentPosMovingAxis.y+__ANIM_SPEED), stopValue);
                    _currentPosMovingAxis.y = newValue;
                    break;
            }
        }
        else{ // Close
            switch(_animAxis){
                case X:
                    stopValue = _topLeftPos.x - _size.x;
                    newValue = std::max(static_cast<int16_t>(_currentPosMovingAxis.x-__ANIM_SPEED), stopValue);
                    _currentPosMovingAxis.x = newValue;
                    break;
                case Y:
                    stopValue = _topLeftPos.y - _size.y;
                    newValue = std::max(static_cast<int16_t>(_currentPosMovingAxis.y-__ANIM_SPEED), stopValue);
                    _currentPosMovingAxis.y = newValue;
                    break;
            }
        }

        if(stopValue == newValue)
            _statusAnim = false;
    }

    return _currentPosMovingAxis;
}

/////////////////////////////////////////////////////////////////////////
//////////////////////       TextureHelper       ///////////////////////
/////////////////////////////////////////////////////////////////////////

void TextureHelper::load_all(SDL_Renderer* renderer){
    load_texture(renderer, "cross", "cross.png");
    load_texture(renderer, "bandit", "bandit.png");
    load_texture(renderer, "bandit_camp", "bandit_camp.png");
    load_texture(renderer, "button_next_turn", "button_next_turn.png");
    load_texture(renderer, "button_skip", "button_skip.png");
    load_texture(renderer, "button_undo_clickable", "button_undo_clickable.png");
    load_texture(renderer, "button_undo_unclickable", "button_undo_unclickable.png");
    load_texture(renderer, "city_hall_lvl1", "city_hall_lvl1.png");
    load_texture(renderer, "city_hall_lvl2", "city_hall_lvl2.png");
    load_texture(renderer, "city_hall_lvl3", "city_hall_lvl3.png");
    load_texture(renderer, "city_hall_lvl4", "city_hall_lvl4.png");
    load_texture(renderer, "face_angry", "face_angry.png");
    load_texture(renderer, "face_chockbart", "face_chockbart.png");
    load_texture(renderer, "face_mischievous", "face_mischievous.png");
    load_texture(renderer, "face_mischievous_all_time", "face_mischievous_all_time.png");
    load_texture(renderer, "face_smile", "face_smile.png");
    load_texture(renderer, "face_worried", "face_worried.png");
    load_texture(renderer, "hero", "hero.png");
    load_texture(renderer, "knight", "knight.png");
    load_texture(renderer, "nail", "nail.png");
    load_texture(renderer, "pikemen", "pikemen.png");
    load_texture(renderer, "tower", "tower.png");
    load_texture(renderer, "villager", "villager.png");
    load_texture(renderer, "wtf", "wtf.png");
}


void TextureHelper::free_all(){
    for(auto [id, tex] : _texturesLoader){
        SDL_DestroyTexture(tex);
    }
}


void TextureHelper::load_texture(SDL_Renderer* renderer, std::string id, std::string filename){
    SDL_Surface* surface = IMG_Load((_assetsPath + filename).c_str());
    if(!surface){
        std::cerr << "SdlWrapper::load_texture : Failed to load texture: " << filename << "." << std::endl;
        exit(1);
    }

    SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);

    if(!tex){
        std::cerr << "SdlWrapper::load_texture : Failed to create texture for " << filename << " | " << SDL_GetError() << std::endl;
        exit(1);
    }
        
    _texturesLoader.insert({id, tex});
}


void TextureHelper::display_texture(SDL_Renderer* renderer, std::string tex_key, i16Point center, vec2_t<float> offset, float wFactor, float hFactor, bool affectedByZoom, float zoomFactor){
    SDL_Texture* tex = get_texture(tex_key);

    int width, height;
    SDL_QueryTexture(tex, nullptr, nullptr, &width, &height);

    i16Point size = {static_cast<int16_t>(width*wFactor), static_cast<int16_t>(height*hFactor)};
    if(affectedByZoom)
        size = {static_cast<int16_t>((size.x*(size.y+_zoom*zoomFactor))/(size.y)),static_cast<int16_t>(size.y+_zoom*zoomFactor)};
    
    i16Point topLeft = center - (size/2);

    SDL_Rect pos = {
        static_cast<int16_t>(topLeft.x+(size.x*offset.x)),
        static_cast<int16_t>(topLeft.y+(size.y*offset.y)),
        size.x,
        size.y
    };
    SDL_RenderCopy(renderer, tex, nullptr, &pos);
}