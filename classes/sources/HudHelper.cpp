#include "HudHelper.hpp"

/////////////////////////////////////////////////////////////////////////
////////////////////////       HudHelper       //////////////////////////
/////////////////////////////////////////////////////////////////////////

HudHelper::HudHelper(
    std::shared_ptr<SDL_Renderer> renderer,
    std::shared_ptr<std::map<enum ColorEnum,std::vector<uint8_t>>> colorsUtils, 
    std::shared_ptr<TextureHelper> texHelper,
    std::shared_ptr<FontHershey> fontHelper,
    int8_t nbOfPlayer,
    uint widthW, uint heightW
) : _renderer(renderer), _colorsUtils {colorsUtils}, _texHelper {texHelper}, _fontHelper{fontHelper}
{
    _hudStatus = std::make_unique<std::map<BoxName, std::unique_ptr<FakeHud>>>();

    for(int i=0; i<=IGNORE; ++i){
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
            case END_GAME:{
                _centerEndGame = {static_cast<int16_t>(widthW/2), static_cast<int16_t>(heightW/2)};
                (*_hudStatus)[index] = std::make_unique<Hud>(false, _centerEndGame - _sizeEndGame/2);
                break;
            }
            case QUIT_BUTTON:
                (*_hudStatus)[index] = std::make_unique<Hud>(false, _centerEndGame + (i16Point){-70, 60});
                break;
            default:{
                (*_hudStatus)[index] = std::make_unique<FakeHud>();
                break;
            }
        }
    }          
};


void HudHelper::draw_pourcentage_bar(int8_t nbPlayers, std::unique_ptr<std::vector<float>> pourcentage){
    i16Point topLeft = _centerPourcentageBar-_sizePourcentageBar/2;
    int16_t shrink = 3;

    auto lambda_compute_pourcentage_rect = [this, topLeft, shrink](int16_t width, int16_t offset, std::vector<uint8_t> color){
        draw_rounded_rect(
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

    draw_rounded_rect(pTopLeft1.x, pTopLeft1.y, sizeB1.x, sizeB1.y, _radiusRoundedRect, (*_colorsUtils)[HUD_BLACK], 255);
    draw_rounded_rect(pTopLeft2.x, pTopLeft2.y, sizeB2.x, sizeB2.y, _radiusRoundedRect, (*_colorsUtils)[HUD_BORDER], 255);
    draw_rounded_rect(topLeft.x, topLeft.y, _sizePourcentageBar.x, _sizePourcentageBar.y*0.8f, _radiusRoundedRect, (*_colorsUtils)[HUD_BLACK], 255);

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


void HudHelper::draw_shop_items(
    const std::shared_ptr<std::vector<std::unique_ptr<Box>>>& detectBoxes, int coinStock
){
    i16Point topLeft = (*_hudStatus)[CITY_SHOP]->get_current_pos();
    std::stack<ShopTexData> stackShop;
    int16_t allXOffset = 0;

    stackShop.emplace((ShopTexData){"villager", static_cast<uint8_t>((coinStock >= __UNIT_VILLAGER_COST)?255:__SHOP_ALPHA_UNAVAILABLE_UNIT), SHOP_VILLAGER, {-__SHOP_SPACE_BETWEEN_UNIT,12}, __UNIT_VILLAGER_COST});

    if(coinStock >= __UNIT_VILLAGER_COST)
        stackShop.emplace((ShopTexData){"pikemen", static_cast<uint8_t>((coinStock >= __UNIT_PIKEMEN_COST)?255:__SHOP_ALPHA_UNAVAILABLE_UNIT), SHOP_PIKEMEN, {0,8}, __UNIT_PIKEMEN_COST});
    if(coinStock >= __UNIT_PIKEMEN_COST){
        stackShop.emplace((ShopTexData){"knight", static_cast<uint8_t>((coinStock >= __UNIT_KNIGHT_COST)?255:__SHOP_ALPHA_UNAVAILABLE_UNIT), SHOP_KNIGHT, {0,9}, __UNIT_KNIGHT_COST});
    }
    if(coinStock >= __UNIT_KNIGHT_COST)
        stackShop.emplace((ShopTexData){"hero", static_cast<uint8_t>((coinStock >= __UNIT_HERO_COST)?255:__SHOP_ALPHA_UNAVAILABLE_UNIT), SHOP_HERO, {0,8}, __UNIT_HERO_COST});

    stackShop.emplace((ShopTexData){"tower", static_cast<uint8_t>((coinStock >= __UNIT_TOWER_COST)?255:__SHOP_ALPHA_UNAVAILABLE_UNIT), SHOP_TOWER, {+__SHOP_SPACE_BETWEEN_UNIT*3,1}, __UNIT_TOWER_COST});

    size_t sizeStack = stackShop.size();
    allXOffset += (sizeStack-1)*__SHOP_SPACE_BETWEEN_UNIT + __SHOP_SPACE_BETWEEN_UNIT*2;

    for(int i=0; !stackShop.empty(); i++){
        ShopTexData tex = stackShop.top();
        stackShop.pop();

        i16Point sizeUnit = _texHelper->get_size_texture(tex.texName);
        i16Point centerTex = topLeft + _sizeShop/2 + (sizeUnit * (sizeStack/2 - i))*(i16Point){1, 0} - (_sizeShop/3)*(i16Point){0, 1} + tex.offset;
        if(i != 0){
            centerTex.x -= __SHOP_SPACE_BETWEEN_UNIT*i - allXOffset/2;
        }

        // Set boxes for click detection
        std::unique_ptr<Box> shopUnit = std::make_unique<Box>();
        shopUnit->name = tex.boxName;

        shopUnit->coords = {centerTex - sizeUnit/2, centerTex + sizeUnit/2};
        detectBoxes->push_back(std::move(shopUnit));

        // Draw price if the village can't afford it
        if(tex.alpha != 255){
            i16Point centerText = (centerTex + (i16Point){0,static_cast<int16_t>(sizeUnit.y/3)});
            float textSize = 0.4f;
            _fontHelper->write_with_hershey_font(
                _renderer,
                centerText,
                true,
                std::to_string(tex.cost) + "  ",
                textSize,
                2,
                (*_colorsUtils)[HUD_BLACK],
                255
            );

            _texHelper->display_coin_stack(
                centerText+(i16Point){static_cast<int16_t>(_fontHelper->get_space(' ')*2*textSize),0}, true,
                3, 0.6, 0.6f, false
            );
        }

        // Display tex
        _texHelper->display_texture(tex.texName, centerTex, {0.f, 0.f}, 1.f, 1.f, false, 0.f, tex.alpha);
    }
}


std::unique_ptr<Box> HudHelper::draw_quit_button(){
    i16Point sizeQuitButton = (i16Point){50,50};
    i16Point topLeftQuitButton= (_centerEndGame + i16Point{0, 50}) - sizeQuitButton;

    return std::move(draw_button("button_next_turn", QUIT_BUTTON, false));
}


void HudHelper::draw_other_city_status(int16_t yRayHexagon){
    shrTile tile = std::get<0>(_tupleOppStatusCityData);
    if(tile != nullptr){
        i16Point centroidCity = std::get<0>(_tupleOppStatusCityData)->get_centroid() + (i16Point){0, static_cast<int16_t>(yRayHexagon/2)};
        
        _texHelper->display_texture("display_city_stat", centroidCity, {0.f, 0.f}, 2.3f, 0.65f, false, 0.6f);
        
        int treasury = ((tile->get_unit_type() == UT::CITY)?(std::get<2>(_tupleOppStatusCityData)):(std::get<1>(_tupleOppStatusCityData)));
        int income = std::get<3>(_tupleOppStatusCityData) - std::get<4>(_tupleOppStatusCityData) - std::get<5>(_tupleOppStatusCityData);
        std::string sign = (income>=0)?"+":"-";
        std::string onlyCity = sign + std::to_string(abs(income)) + " -> " + std::to_string(treasury + income);

        _fontHelper->write_with_hershey_font(
            _renderer,
            centroidCity, true,
            std::to_string(treasury) + ((tile->get_unit_type() == UT::CITY)?(onlyCity):""),
            0.4f,
            1.f,
            (*_colorsUtils)[HUD_BLACK],
            255
        );
    }
}


void HudHelper::draw_end_game(const std::shared_ptr<std::vector<std::unique_ptr<Box>>>& detectBoxes, std::shared_ptr<Player> winner, int numberOfTurn){
    i16Point topLeftPos = (*_hudStatus)[END_GAME]->get_current_pos();

    // Black border
    int16_t widthB1  = _blackBorder.x*2 + _brownBorder.x*2 + _sizeEndGame.x;
    int16_t heightB1 = _blackBorder.y*2 + _brownBorder.y*2 + _sizeEndGame.y;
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

    draw_rounded_rect(pxB1, pyB1, widthB1, heightB1, _radiusRoundedRect, (*_colorsUtils)[HUD_BLACK], 255);
    draw_rounded_rect(pxB2, pyB2, widthB2, heightB2, _radiusRoundedRect, (*_colorsUtils)[HUD_BORDER], 255);
    draw_rounded_rect(pxB3, pyB3, widthB3, heightB3, _radiusRoundedRect, (*_colorsUtils)[HUD_BACK_BRIGHT], 255);

    _fontHelper->write_with_hershey_font(
        _renderer,
        _centerEndGame - (i16Point){0, 70},
        true,
        "We have a winner !",
        1.f,
        2,
        (*_colorsUtils)[HUD_BLACK],
        255
    );

    _fontHelper->write_with_hershey_font(
        _renderer,
        _centerEndGame - (i16Point){0, 20},
        true,
        "  Bravo to " + winner->get_name() + ", you have won",
        0.7f,
        1,
        (*_colorsUtils)[HUD_BLACK],
        255
    );

    _fontHelper->write_with_hershey_font(
        _renderer,
        _centerEndGame + (i16Point){0, 15},
        true,
        " in " + std::to_string(numberOfTurn) + " turns",
        0.7f,
        1,
        (*_colorsUtils)[HUD_BLACK],
        255
    );

    detectBoxes->push_back(draw_quit_button());
    i16Point posCenterButton = _centerEndGame + (i16Point){0, 85};
    i16Point sizeText =  {120, 35};

    i16Point topLeft = posCenterButton - sizeText/2;

    draw_rounded_rect(topLeft.x, topLeft.y, sizeText.x, sizeText.y, 1, (*_colorsUtils)[HUD_BUTTON], 255);

    _fontHelper->write_with_hershey_font(
        _renderer,
        posCenterButton,
        true,
        " QUIT GAME",
        0.7f,
        2,
        (*_colorsUtils)[HUD_BLACK],
        255
    );
}


void HudHelper::draw_city_stats(std::shared_ptr<Player> currentPlayer, int coinStock, int totalUpKeep){
    i16Point topLeft = (*_hudStatus)[CITY_STAT]->get_current_pos();
    i16Point topLeftMsg = topLeft+_sizeCityStat/2 + (i16Point){static_cast<int16_t>(_sizeCityStat.x/8), static_cast<int16_t>(-_sizePourcentageBar.y*0.75f)};

    std::string gain = std::to_string(abs(totalUpKeep));
    std::string sign = "";

    if(totalUpKeep >= 0)
        sign = "+";
    else if(totalUpKeep < 0)
        sign = "-";

    int16_t sizeGain = (sign == "")?0:static_cast<int16_t>(_fontHelper->get_space(*sign.c_str())*0.55f);
    for(char c : gain){
        sizeGain += static_cast<int16_t>(_fontHelper->get_space(c)*0.55f);
    }

    i16Point sizeMsg = _fontHelper->write_with_hershey_font(
        _renderer,
        topLeftMsg,
        false,
        std::to_string(coinStock) + " " + sign + gain,
        0.55f,
        2,
        (*_colorsUtils)[HUD_BLACK],
        255
    );

    std::string stonkMood = (totalUpKeep < 0)?"nostonk_upkeep":"stonk_upkeep";
    _texHelper->display_texture(stonkMood, topLeftMsg+sizeMsg/2 + (i16Point){static_cast<int16_t>(sizeGain*1.7f), 0}, {0,0}, 1.f, 1.f, false, 0.f);
    _texHelper->display_texture("treasury", topLeftMsg+sizeMsg/2 - (i16Point){static_cast<int16_t>(sizeMsg.x - 10), 0}, {0,0}, 1.f, 1.f, false, 0.f);

    // Draw cityHall and name of the player
    uint8_t lvlCityHall = 1;
    float sizeCityHall = 0.8;

    if(coinStock >= __UNIT_PIKEMEN_COST){
        lvlCityHall += 1; 
        sizeCityHall -= 0.08;
    }
    if(coinStock >= __UNIT_KNIGHT_COST){
        lvlCityHall += 1; 
        sizeCityHall -= 0.08;
    }
    if(coinStock >= __UNIT_HERO_COST){
        lvlCityHall += 1; 
        sizeCityHall -= 0.08;
    }

    i16Point centerCityHall = topLeft+_sizeCityStat/2 - (i16Point){static_cast<int16_t>(_sizeCityStat.x*0.40f), static_cast<int16_t>(_sizePourcentageBar.y/2)};
    std::string nameCityHall = "city_hall_lvl"+std::to_string(lvlCityHall);
    _texHelper->display_texture(nameCityHall, centerCityHall, {0,0}, sizeCityHall, sizeCityHall, false, 0.f);
    i16Point sizeCityHallTex = _texHelper->get_size_texture(nameCityHall);

    _fontHelper->write_with_hershey_font(
        _renderer,
        centerCityHall + (i16Point){static_cast<int16_t>(sizeCityHallTex.x/3), static_cast<int16_t>(-__Y_SIZE_FONT*0.7f/2)},
        false,
        " "+currentPlayer->get_name(),
        0.60f,
        2,
        (*_colorsUtils)[HUD_BLACK],
        255
    );
}


void HudHelper::draw_stat_shop_panels(
    const std::shared_ptr<std::vector<std::unique_ptr<Box>>>& detectBoxes,
    std::shared_ptr<Player> currentPlayer, int coinStock, int totalUpKeep
){
    auto lambda_draw_layout = [this, currentPlayer](BoxName boxName, i16Point topLeftPos){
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

        draw_rounded_rect(pxB1, pyB1, widthB1, heightB1, _radiusRoundedRect, (*_colorsUtils)[HUD_BLACK], 255);
        draw_rounded_rect(pxB2, pyB2, widthB2, heightB2, _radiusRoundedRect, (*_colorsUtils)[HUD_BORDER], 255);
        draw_rounded_rect(pxB3, pyB3, widthB3, heightB3, _radiusRoundedRect, (*_colorsUtils)[(boxName == CITY_SHOP)?HUD_BACK_DARK:HUD_BACK_BRIGHT], 255);
        
        if(boxName == CITY_SHOP){
            // Black border
            int16_t gapB3toB4 = 20;
            int16_t widthB4  = widthB3 - _blackBorder.x*2;
            int16_t heightB4 = heightB3 - _blackBorder.y*2 + gapB3toB4;
            int16_t pxB4 = pxB3 + _blackBorder.y;
            int16_t pyB4 = pyB3 + _blackBorder.y + gapB3toB4;
            
            draw_rounded_rect(pxB4, pyB4, widthB4, heightB4, 1, (*_colorsUtils)[HUD_BLACK], 255);

            // Color player background
            int16_t widthB5  = widthB4 - _blackBorder.y*2;;
            int16_t heightB5 = heightB4 - _blackBorder.y*2;
            int16_t pxB5 = pxB4 + _blackBorder.y;
            int16_t pyB5 = pyB4 + _blackBorder.y;
            ColorEnum colorPlayerUnconnected = static_cast<ColorEnum>(currentPlayer->get_color()-1);

            draw_rounded_rect(pxB5, pyB5, widthB5, heightB5, 1, (*_colorsUtils)[colorPlayerUnconnected], 255);
        }
    };

    // Draw shop
    i16Point topLeft = (*_hudStatus)[CITY_SHOP]->get_current_pos();
    lambda_draw_layout(CITY_SHOP, topLeft);

    i16Point sizeCross = _texHelper->get_size_texture("cross_black");
    int16_t cCrossX = _centerShop.x + _sizeShop.x/2 - sizeCross.x/2;
    int16_t cCrossY = topLeft.y + _blackBorder.y + _brownBorder.y +10;
    i16Point topLeftCross = (i16Point){cCrossX, cCrossY} - sizeCross/2;
    _texHelper->display_texture("cross_black", {cCrossX, cCrossY}, {0.f, 0.f}, 1.f, 1.f, false, 0.f);

    std::unique_ptr<Box> shopCloseBox = std::make_unique<Box>();
    shopCloseBox->name = CITY_SHOP;
    shopCloseBox->coords = {topLeftCross, topLeftCross + sizeCross};

    detectBoxes->push_back(std::move(shopCloseBox));

    // Draw units shop
    draw_shop_items(detectBoxes, coinStock);
    
    // Draw city stat
    topLeft = (*_hudStatus)[CITY_STAT]->get_current_pos();
    lambda_draw_layout(CITY_STAT, topLeft);

    draw_city_stats(currentPlayer, coinStock, totalUpKeep);

    // Ignore detect box to avoid unnecessary closing of the city shop and city stat
    i16Point topLeftShop = (*_hudStatus)[CITY_SHOP]->get_current_pos();
    std::unique_ptr<Box> ignoreBox = std::make_unique<Box>();
    ignoreBox->name = IGNORE;
    ignoreBox->coords = {topLeftShop, topLeftShop + _sizeShop};
    detectBoxes->push_back(std::move(ignoreBox));
}


void HudHelper::draw_status_hud(
    std::shared_ptr<std::vector<std::unique_ptr<Box>>> detectBoxes,
    int8_t nbOfPlayer, std::shared_ptr<std::vector<std::shared_ptr<Player>>> players, int8_t currentPlayer
){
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

    draw_rounded_rect(pxButton, pyB1, widthButton1, heightButton1, _radiusRoundedRect, (*_colorsUtils)[HUD_BLACK], 255);
    draw_rounded_rect(pxButton, pyB2, widthButton2, heightButton2, _radiusRoundedRect, (*_colorsUtils)[HUD_BORDER], 255);
    draw_rounded_rect(pxButton+_brownBorder.x, pyB2+_brownBorder.y, widthButton3, heightButton3, _radiusRoundedRect, (*_colorsUtils)[HUD_BACK_DARK], 255);

    std::string textureName = ((*_hudStatus)[STATUS_BAR]->get_status() == (*_hudStatus)[STATUS_BAR]->get_status_anim())?"open_button":"cross";
    _texHelper->display_texture(
        textureName, 
        {static_cast<int16_t>(pxButton+(widthButton2/2)+_brownBorder.y), static_cast<int16_t>(pyB2+(heightButton2/2))}, // Center
        {0,0},  // Offset
        1.f, 1.f, // width factor and height factor
        false, // Is it affected by zoom?
        0
    );

    // Hud background
    draw_rounded_rect(pxB1, pyB1, widthB1, heightB1, _radiusRoundedRect, (*_colorsUtils)[HUD_BLACK], 255);
    draw_rounded_rect(pxB2, pyB2, widthB2, heightB2, _radiusRoundedRect, (*_colorsUtils)[HUD_BORDER], 255);

    // Hud tab
    int16_t pxHud = pxB1+ _brownBorder.x;
    
    std::vector<uint8_t> color = (*_colorsUtils)[HUD_BACK_BRIGHT];

    for(int id=0; id<players->size(); ++id){
        int16_t pyHud = pyB1 + _blackBorder.y + id*(_sizeHudStatusBar.y+_brownBorder.y) + _brownBorder.y;
        draw_rounded_rect(pxHud, pyHud, _sizeHudStatusBar.x, _sizeHudStatusBar.y, _radiusRoundedRect, color, 255);
        draw_status_text((*players)[id], currentPlayer, pxHud, pyHud, _sizeHudStatusBar.x, _sizeHudStatusBar.y);
    }

    // Close/Open detection box button
    std::unique_ptr<Box> detectZoneClose = std::make_unique<Box>();
    detectZoneClose->coords = {
        {static_cast<int16_t>(pxButton+_brownBorder.x), static_cast<int16_t>(pyB2+_brownBorder.y)}, 
        {static_cast<int16_t>(pxButton+_brownBorder.x+widthButton3), static_cast<int16_t>(pyB2+_brownBorder.y+heightButton3)}
    };
    detectZoneClose->name = STATUS_BAR;
    detectBoxes->push_back(std::move(detectZoneClose));

    i16Point topLeftStatus = (*_hudStatus)[STATUS_BAR]->get_current_pos();
    std::unique_ptr<Box> ignoreBox = std::make_unique<Box>();
    ignoreBox->name = IGNORE;
    ignoreBox->coords = {topLeftStatus, topLeftStatus + (i16Point){widthB1, heightB1}};
    detectBoxes->push_back(std::move(ignoreBox));
}


void HudHelper::draw_status_text(std::shared_ptr<Player> player, int8_t idCurrentPlayer, int16_t topLeftX, int16_t topLeftY, int16_t width, int height){
    // Draw circle
    std::vector<uint8_t> color = (*_colorsUtils)[HUD_BLACK];
    int16_t sizeCircle = 20;
    i16Point centerCircle = (i16Point){static_cast<int16_t>(topLeftX+15), static_cast<int16_t>(topLeftY+20)} + (sizeCircle/2);
    filledCircleRGBA(_renderer.get(), centerCircle.x, centerCircle.y, sizeCircle, color[0], color[1], color[2], 255);
    color = (*_colorsUtils)[player->get_color()];
    int16_t sizeBorderCircle = 1;
    filledCircleRGBA(_renderer.get(), centerCircle.x, centerCircle.y, sizeCircle-sizeBorderCircle*2, color[0], color[1], color[2], 255);

    // Draw emoji
    i16Point sizeTex = _texHelper->get_size_texture(player->get_expression());
    _texHelper->display_texture(
        player->get_expression(),
        centerCircle - sizeTex,
        {1.f, 1.f}, 1.f, 1.f,
        false, 0.f
    );

    // Draw name
    _fontHelper->write_with_hershey_font(
        _renderer,
        (i16Point){static_cast<int16_t>(topLeftX+55), static_cast<int16_t>(topLeftY+20)},
        false,
        player->get_name(),
        0.7f,
        1,
        (*_colorsUtils)[HUD_BLACK],
        255
    );
    
    // Draw nb citiers
    i16Point centerCityIcon = centerCircle + (i16Point){0, 40};
    sizeTex = _texHelper->get_size_texture("city_hall_lvl1");
    _texHelper->display_texture(
        "city_hall_lvl1",
        centerCityIcon - sizeTex/2,
        {1.f, 1.f}, 0.6f, 0.6f,
        false, 0.f
    );

    _fontHelper->write_with_hershey_font(
        _renderer,
        centerCityIcon - sizeTex/2 + (i16Point){static_cast<int16_t>(sizeTex.x*1.25f), 18},
        false,
        "x" + std::to_string(player->get_cities()->size()),
        0.4f,
        2,
        (*_colorsUtils)[HUD_BLACK],
        255
    );

    // Draw turn button
    if(player->get_id() == idCurrentPlayer)
        _texHelper->display_texture(
            "playing_icon",
            (i16Point){topLeftX, topLeftY} + (i16Point){static_cast<int16_t>(width+10), 60}/2,
            {1.f, 1.f}, 0.5f, 0.5f,
            false, 0.f
        );
}
    


void HudHelper::draw_rounded_rect(int16_t px, int16_t py, int16_t width, int16_t height, int8_t radius, std::vector<uint8_t> color, int8_t alpha){
    roundedBoxRGBA(
        _renderer.get(),
        px, py, // x1 y1
        px+width, py+height, // x2 y2
        radius, // radius
        color[0],color[1],color[2],alpha
    );
}


std::unique_ptr<Box> HudHelper::draw_button(std::string nameTex, BoxName nameBox, bool insertOffset){
    i16Point posTopLeft = (*_hudStatus)[nameBox]->get_current_pos();
    i16Point size = _texHelper->get_size_texture(nameTex);
    float widthFactor = 1.f;
    float heightFactor = 1.f;
    size.x = static_cast<int16_t>(size.x*widthFactor);
    size.y = static_cast<int16_t>(size.y*heightFactor);

    if(insertOffset)
        posTopLeft.x -= size.x;

    _texHelper->display_texture(
        nameTex, 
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