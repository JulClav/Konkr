#include "HudHelper.hpp"

/////////////////////////////////////////////////////////////////////////
////////////////////////       HudHelper       //////////////////////////
/////////////////////////////////////////////////////////////////////////

HudHelper::HudHelper(
    std::shared_ptr<std::map<enum ColorEnum,std::vector<uint8_t>>> colorsUtils, 
    std::shared_ptr<TextureHelper> texHelper, 
    int8_t nbOfPlayer,
    uint widthW, uint heightW
) : _colorsUtils {colorsUtils}, _texHelper {texHelper}
{
    _hudStatus = std::make_unique<std::map<BoxName, std::unique_ptr<Hud>>>();

    for(int i=0; i!=FAKE_LAST; ++i){
        BoxName index = static_cast<BoxName>(i);

        switch(index){
            case STATUS_BAR:{
                i16Point topLeft =  {static_cast<int16_t>(-_blackBorder.x),75};
                i16Point size = {static_cast<int16_t>(_blackBorder.x + _brownBorder.x*2 + _sizeHudStatusBar.x), static_cast<int16_t>(_blackBorder.y*2 + _brownBorder.y + (_sizeHudStatusBar.y+_brownBorder.y)*nbOfPlayer)};

                (*_hudStatus)[index] = std::make_unique<HudMoving>(false, false, X, topLeft, size);
                break;
            }
            case CITY_STAT:{
                _centerCityStat = {static_cast<int16_t>(widthW/2),static_cast<int16_t>(heightW-_sizeCityStat.y/2)};
                (*_hudStatus)[index] = std::make_unique<HudMoving>(true, true, Y,
                    (i16Point){static_cast<int16_t>(_centerCityStat.x-_sizeCityStat.x/2), static_cast<int16_t>(_centerCityStat.y+_sizeCityStat.y/2)},
                    _sizeCityStat
                );
                break;
            }
            case CITY_SHOP:{
                _centerShop = {static_cast<int16_t>(widthW/2),static_cast<int16_t>(heightW-_sizeShop.y/2)};
                (*_hudStatus)[index] = std::make_unique<HudMoving>(true, true, Y,
                    (i16Point){static_cast<int16_t>(_centerShop.x-_sizeShop.x/2), static_cast<int16_t>(_centerShop.y+_sizeShop.y/2)},
                    _sizeShop
                );
                break;
            }
            case TURN_BUTTON:
                (*_hudStatus)[index] = std::make_unique<Hud>(false, (i16Point){static_cast<int16_t>(widthW/2+250),static_cast<int16_t>(heightW*0.9f)});
                break;
            case REWIND_BUTTON:
                (*_hudStatus)[index] = std::make_unique<Hud>(false, (i16Point){static_cast<int16_t>(widthW/2-250),static_cast<int16_t>(heightW*0.9f)});
                break;
            case POURCENTAGE_BAR:
                _centerPourcentageBar = {static_cast<int16_t>(widthW/2), static_cast<int16_t>(heightW-_sizePourcentageBar.y/2)};

                (*_hudStatus)[index] = std::make_unique<Hud>(false, _centerPourcentageBar-_sizePourcentageBar/2);
                break;
            default:{
                std::cerr << "HudHelper::HudHelper : switch on enum BoxName has failed." << std::endl;
                exit(1);
                break;
            }
        }
    }          
};


void HudHelper::draw_pourcentage_bar(SDL_Renderer* renderer, int8_t nbPlayers, std::unique_ptr<std::vector<float>> pourcentage){
    i16Point topLeft = _centerPourcentageBar-_sizePourcentageBar/2;
    int16_t shrink = 3;

    auto lambda_compute_pourcentage_rect = [this, &renderer, topLeft, shrink](int16_t width, int16_t offset, std::vector<uint8_t> color){
        draw_rounded_rect(
            renderer,
            topLeft.x + offset + shrink,
            topLeft.y + shrink,
            width - shrink*2,
            (_sizePourcentageBar.y*0.8f)-shrink*2,
            2,
            color, 255
        );
    };

    i16Point sizeB2 = _brownBorder*2 + _sizePourcentageBar;
    i16Point sizeB1 = _blackBorder*2 + sizeB2;
    
    i16Point pTopLeft1 = _centerPourcentageBar-sizeB1/2;
    i16Point pTopLeft2 = _centerPourcentageBar-sizeB2/2;

    draw_rounded_rect(renderer, pTopLeft1.x, pTopLeft1.y, sizeB1.x, sizeB1.y, _radiusRoundedRect, (*_colorsUtils)[HUD_BLACK], 255);
    draw_rounded_rect(renderer, pTopLeft2.x, pTopLeft2.y, sizeB2.x, sizeB2.y, _radiusRoundedRect, (*_colorsUtils)[HUD_BORDER], 255);
    draw_rounded_rect(renderer, topLeft.x, topLeft.y, _sizePourcentageBar.x, _sizePourcentageBar.y*0.8f, _radiusRoundedRect, (*_colorsUtils)[HUD_BLACK], 255);

    int16_t offsetX = 0;
    for(int i=0; i<pourcentage->size(); ++i){
        if((*pourcentage)[i] != 0){
            int16_t rest = 0;
            if(i+1 == pourcentage->size() && _sizePourcentageBar.x-offsetX != 0)
                rest = _sizePourcentageBar.x - static_cast<int16_t>(offsetX + _sizePourcentageBar.x * (*pourcentage)[i]);

            lambda_compute_pourcentage_rect(
                static_cast<int16_t>(_sizePourcentageBar.x * (*pourcentage)[i] + rest),
                offsetX,
                (*_colorsUtils)[static_cast<ColorEnum>(COLOR1+(i*GAP_COLOR_PLAYER))]
            );
            offsetX = static_cast<int16_t>(offsetX + _sizePourcentageBar.x * (*pourcentage)[i]);
        }
    }
}


std::vector<std::unique_ptr<Box>> HudHelper::draw_city_stat(SDL_Renderer* renderer, std::shared_ptr<Player> currentPlayer){
    auto lambda_draw_layout = [this, renderer, currentPlayer](BoxName boxName, i16Point topLeftPos){
        // Black border
        int16_t widthB1  = _blackBorder.x*2 + _brownBorder.x*2 + _sizeCityStat.x;
        int16_t heightB1 = _blackBorder.y*2 + _brownBorder.y*2 + _sizeCityStat.y;
        int16_t pxB1 = topLeftPos.x;
        int16_t pyB1 = topLeftPos.y;

        // Brown border
        int16_t widthB2  = widthB1 - _blackBorder.x*2;
        int16_t heightB2 = heightB1 - _blackBorder.y*2;
        int16_t pxB2 = pxB1 + _blackBorder.y;
        int16_t pyB2 = pyB1 + _blackBorder.y;

        // Background
        int16_t widthB3  = widthB2 - _brownBorder.x*2;
        int16_t heightB3 = heightB2 - _brownBorder.y*2;
        int16_t pxB3 = pxB2 + _brownBorder.y;
        int16_t pyB3 = pyB2 + _brownBorder.y;

        draw_rounded_rect(renderer, pxB1, pyB1, widthB1, heightB1, _radiusRoundedRect, (*_colorsUtils)[HUD_BLACK], 255);
        draw_rounded_rect(renderer, pxB2, pyB2, widthB2, heightB2, _radiusRoundedRect, (*_colorsUtils)[HUD_BORDER], 255);
        draw_rounded_rect(renderer, pxB3, pyB3, widthB3, heightB3, _radiusRoundedRect, (*_colorsUtils)[(boxName == CITY_SHOP)?HUD_BACK_DARK:HUD_BACK_BRIGHT], 255);
        
        if(boxName == CITY_SHOP){
            // Black border
            int16_t gapB3toB4 = 20;
            int16_t widthB4  = widthB3 - _blackBorder.x*2;
            int16_t heightB4 = heightB3 - _blackBorder.y*2 + gapB3toB4;
            int16_t pxB4 = pxB3 + _blackBorder.y;
            int16_t pyB4 = pyB3 + _blackBorder.y + gapB3toB4;
            
            draw_rounded_rect(renderer, pxB4, pyB4, widthB4, heightB4, 1, (*_colorsUtils)[HUD_BLACK], 255);

            // Color player background
            int16_t widthB5  = widthB4 - _blackBorder.y*2;;
            int16_t heightB5 = heightB4 - _blackBorder.y*2;
            int16_t pxB5 = pxB4 + _blackBorder.y;
            int16_t pyB5 = pyB4 + _blackBorder.y;
            ColorEnum colorPlayerUnconnected = static_cast<ColorEnum>(currentPlayer->get_color()-1);

            draw_rounded_rect(renderer, pxB5, pyB5, widthB5, heightB5, 1, (*_colorsUtils)[colorPlayerUnconnected], 255);
        }
    };

    // Draw shop
    i16Point topLeft = (*_hudStatus)[CITY_SHOP]->get_current_pos();
    lambda_draw_layout(CITY_SHOP, topLeft);

    i16Point sizeCross = _texHelper->get_size_texture("cross_black");
    int16_t cCrossX = _centerShop.x + _sizeShop.x/2 - sizeCross.x/2;
    int16_t cCrossY = topLeft.y + _blackBorder.y + _brownBorder.y +10;
    i16Point topLeftCross = (i16Point){cCrossX, cCrossY} - sizeCross/2;

    _texHelper->display_texture(renderer, "cross_black", {cCrossX, cCrossY}, {0.f, 0.f}, 1.f, 1.f, false, 0.f);

    // Draw city stat
    topLeft = (*_hudStatus)[CITY_STAT]->get_current_pos();
    lambda_draw_layout(CITY_STAT, topLeft);

    std::vector<std::unique_ptr<Box>> detectBoxes;
    std::unique_ptr<Box> shopCloseBox = std::make_unique<Box>();
    shopCloseBox->name = CITY_SHOP;
    shopCloseBox->coords = {topLeftCross, topLeftCross + sizeCross};
    detectBoxes.push_back(std::move(shopCloseBox));

    return detectBoxes;
}


std::unique_ptr<Box> HudHelper::draw_status_hud(SDL_Renderer* renderer, int8_t nbOfPlayer, std::shared_ptr<std::vector<std::shared_ptr<Player>>> players){
    int16_t widthB1  = _blackBorder.x + _brownBorder.x*2 + _sizeHudStatusBar.x;
    int16_t heightB1 = _blackBorder.y*2 + _brownBorder.y + (_sizeHudStatusBar.y+_brownBorder.y)*nbOfPlayer;
    i16Point topLeftPos = (*_hudStatus)[STATUS_BAR]->get_current_pos();
    int16_t pxB1 = topLeftPos.x;
    int16_t pyB1 = topLeftPos.y;

    int16_t widthB2  = widthB1 - _blackBorder.x;
    int16_t heightB2 = heightB1- _blackBorder.y*2;
    int16_t pxB2 = pxB1;
    int16_t pyB2 = pyB1 + _blackBorder.y;

    // Hud button
    int16_t pxButton = pxB1+widthB1-_radiusRoundedRect-_brownBorder.x-_blackBorder.x;
    int16_t widthButton1 = _blackBorder.x*2 + _brownBorder.x*2 + _sizeButtonStatusBar.x;
    int16_t heightButton1 = _blackBorder.y*2 + _brownBorder.y*2 + _sizeButtonStatusBar.y;
    int16_t widthButton2 = widthButton1 - _blackBorder.x;
    int16_t heightButton2 = heightButton1 - _blackBorder.y*2;
    int16_t widthButton3 = widthButton1 - _blackBorder.x - _brownBorder.x*2;
    int16_t heightButton3 = heightButton1 - _blackBorder.y*2 - _brownBorder.y*2;

    draw_rounded_rect(renderer, pxButton, pyB1, widthButton1, heightButton1, _radiusRoundedRect, (*_colorsUtils)[HUD_BLACK], 255);
    draw_rounded_rect(renderer, pxButton, pyB2, widthButton2, heightButton2, _radiusRoundedRect, (*_colorsUtils)[HUD_BORDER], 255);
    draw_rounded_rect(renderer, pxButton+_brownBorder.x, pyB2+_brownBorder.y, widthButton3, heightButton3, _radiusRoundedRect, (*_colorsUtils)[HUD_BACK_DARK], 255);

    std::string textureName = ((*_hudStatus)[STATUS_BAR]->get_status() == (*_hudStatus)[STATUS_BAR]->get_status_anim())?"open_button":"cross";
    _texHelper->display_texture(
        renderer, textureName, 
        {static_cast<int16_t>(pxButton+(widthButton2/2)+_brownBorder.y), static_cast<int16_t>(pyB2+(heightButton2/2))}, // Center
        {0,0},  // Offset
        1.f, 1.f, // width factor and height factor
        false, // Is it affected by zoom?
        0
    );

    // Hud background
    draw_rounded_rect(renderer, pxB1, pyB1, widthB1, heightB1, _radiusRoundedRect, (*_colorsUtils)[HUD_BLACK], 255);
    draw_rounded_rect(renderer, pxB2, pyB2, widthB2, heightB2, _radiusRoundedRect, (*_colorsUtils)[HUD_BORDER], 255);

    // Hud tab
    int16_t pxHud = pxB1+ _brownBorder.x;
    
    std::vector<uint8_t> color = (*_colorsUtils)[HUD_BACK_BRIGHT];

    for(int id=0; id<players->size(); ++id){
        int16_t pyHud = pyB1 + _blackBorder.y + id*(_sizeHudStatusBar.y+_brownBorder.y) + _brownBorder.y;
        draw_rounded_rect(renderer, pxHud, pyHud, _sizeHudStatusBar.x, _sizeHudStatusBar.y, _radiusRoundedRect, color, 255);
    }

    // Close/Open detection box button
    std::unique_ptr<Box> detectZone = std::make_unique<Box>();
    detectZone->coords = {
        {static_cast<int16_t>(pxButton+_brownBorder.x), static_cast<int16_t>(pyB2+_brownBorder.y)}, 
        {static_cast<int16_t>(pxButton+_brownBorder.x+widthButton3), static_cast<int16_t>(pyB2+_brownBorder.y+heightButton3)}
    };
    detectZone->name = STATUS_BAR;
    return std::move(detectZone);
}

void HudHelper::draw_rounded_rect(SDL_Renderer* renderer, int16_t px, int16_t py, int16_t width, int16_t height, int8_t radius, std::vector<uint8_t> color, int8_t alpha){
    roundedBoxRGBA(
        renderer,
        px, py, // x1 y1
        px+width, py+height, // x2 y2
        radius, // radius
        color[0],color[1],color[2],alpha
    );
}


std::unique_ptr<Box> HudHelper::draw_button(SDL_Renderer* renderer, std::string nameTex, BoxName nameBox, bool insertOffset){
    i16Point posTopLeft = (*_hudStatus)[nameBox]->get_current_pos();
    i16Point size = _texHelper->get_size_texture(nameTex);
    float widthFactor = 1.f;
    float heightFactor = 1.f;
    size.x = static_cast<int16_t>(size.x*widthFactor);
    size.y = static_cast<int16_t>(size.y*heightFactor);

    if(insertOffset)
        posTopLeft.x -= size.x;

    _texHelper->display_texture(
        renderer, nameTex, 
        posTopLeft + (size/2), // Center
        {0,0},  // Offset
        widthFactor, heightFactor, // width factor and height factor
        false, // Is it affected by zoom?
        0 // Zoom step factor
    );

    std::unique_ptr<Box> detectZone = std::make_unique<Box>();
    detectZone->coords = {
        posTopLeft, 
        posTopLeft+size
    };
    detectZone->name = nameBox;
    return std::move(detectZone);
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
    std::cout << "  -> Loading textures...";

    for (const auto & entry : std::filesystem::directory_iterator("assets/")){
        std::string path = entry.path();

        std::size_t lengthDir = _assetsPath.length();
        std::size_t lengthFormat = 4;

        std::string filename = path.substr(lengthDir,path.length()-lengthDir);
        std::string filenameWithoutFormat = filename.substr(0,filename.length()-lengthFormat);
        load_texture(renderer, filenameWithoutFormat, filename);
    }

    std::cout << "OK" << std::endl ;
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


SDL_Texture* TextureHelper::get_texture(std::string id){
    SDL_Texture* tex = _texturesLoader[id];
    if(tex == nullptr){
        std::cerr << "TextureHelper::load_texture : The given texture id \"" << id << "\" don't exist." << std::endl;
        exit(1);
    }
    return tex;
}


i16Point TextureHelper::get_size_texture(std::string tex_key){
    SDL_Texture* tex = get_texture(tex_key);

    int width, height;
    SDL_QueryTexture(tex, nullptr, nullptr, &width, &height);
    return {static_cast<int16_t>(width),static_cast<int16_t>(height)};
}


void TextureHelper::display_texture(SDL_Renderer* renderer, std::string tex_key, i16Point center, vec2_t<float> offset, float wFactor, float hFactor, bool affectedByZoom, float zoomFactor){
    SDL_Texture* tex = get_texture(tex_key);
    i16Point dim = get_size_texture(tex_key);

    int width = dim.x; int height = dim.y;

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