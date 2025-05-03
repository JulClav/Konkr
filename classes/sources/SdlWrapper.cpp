#include "SdlWrapper.hpp"

/////////////////////////////////////////////////////////////////////////
////////////////////////        SdlWrapper       ////////////////////////
/////////////////////////////////////////////////////////////////////////

SdlWrapper::SdlWrapper(uint width, uint height){
    if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
        std::cout<<"error initializing SDL: "<<SDL_GetError()<<std::endl;
    }

    if (!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG)) {
        SDL_Log("IMG_Init failed: %s", IMG_GetError());
    }
    
    _screenWidth = width;
    _screenHeight = height;

    _colorsUtils = std::make_shared<std::map<ColorEnum, std::vector<uint8_t>>>();

    (*_colorsUtils) = {
        {EMPTY, {51,125,160}},
        {WHITE_COLOR, {255,255,255}},
        {BLACK_BORDER_TILE, {20,20,20}},
        {WAWE_BORDER_TILE, {195,205,210}},
        {MUD, {88,64,66}},
        {HUD_BLACK, {0,0,1}},
        {HUD_BORDER, {221,186,127}},
        {HUD_BACK_BRIGHT, {244,228,212}},
        {HUD_BACK_DARK, {143,121,83}},
        {HUD_BUTTON, {218, 175, 108}},
        {NO_LAND, {75,50,52}},
        {NO_LAND_HIGHLIGHT, {75,50,52}},
        {COLOR1, {0,142,0}}, // GREEN
        {COLOR1_UNCONNECTED, {0,107,0}},
        {COLOR1_HIGHLIGHT, {0,107,0}},
        {COLOR2, {226,110,75}}, // RED
        {COLOR2_UNCONNECTED, {170, 83, 56}},
        {COLOR2_HIGHLIGHT, {170, 83, 56}},
        {COLOR3, {244,188,81}}, // YELLOW
        {COLOR3_UNCONNECTED, {183, 141, 61}},
        {COLOR3_HIGHLIGHT, {183, 141, 61}},
        {COLOR4, {90,218,39}},  // LIGHT_GREEN
        {COLOR4_UNCONNECTED, {68, 164, 29}},
        {COLOR4_HIGHLIGHT, {68, 164, 29}},
    };
 
    (*_animClock) = -1;
    (*_rayHexagon) = 50;
}


void SdlWrapper::init_window(int8_t nbOfPlayer){
    // Initialize attributs
    _window = std::shared_ptr<SDL_Window>(
        SDL_CreateWindow("Konkr CPP - JxA", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, _screenWidth, _screenHeight, SDL_WINDOW_SHOWN | SDL_WINDOW_ALLOW_HIGHDPI),
        SDL_DestroyWindow
    );

    if(!_window){
        std::cerr << "SdlWrapper::init_window : Window is NULL!" << std::endl;
        exit(1);
    }
    
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1");
    _renderer = std::shared_ptr<SDL_Renderer>(
        SDL_CreateRenderer(_window.get(), -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC),
        SDL_DestroyRenderer
    );

    if(!_renderer){
        std::cerr << "SdlWrapper::init_window : Renderer is NULL!" << std::endl;
        exit(1);
    }
    
    SDL_RenderSetLogicalSize(_renderer.get(), _screenWidth, _screenHeight);

    _texHelper = std::make_shared<TextureHelper>(_renderer);
    _polyHelper = std::make_unique<PolyHelper>(_renderer, _animClock, _texHelper, _rayHexagon, _colorsUtils);
    _hudHelper = std::make_unique<HudHelper>(_renderer, _colorsUtils, _texHelper, _fontHelper, nbOfPlayer, _screenWidth, _screenHeight);
}


std::shared_ptr<std::vector<std::unique_ptr<Box>>> SdlWrapper::draw_huds(
    std::shared_ptr<PlayerHelper> playerHelper, std::unique_ptr<std::vector<float>> pourcentage, std::string mapName,
    bool drawStatHud, int coinStock, int totalUpKeep, std::shared_ptr<Player> winner)
{   
    int8_t nbPlayers = playerHelper->get_nb_players();
    std::shared_ptr<std::vector<std::shared_ptr<Player>>> players = playerHelper->get_players();
    long int numTurn = playerHelper->get_num_turn();
    std::shared_ptr<std::vector<std::unique_ptr<Box>>> detectBoxes = std::make_shared<std::vector<std::unique_ptr<Box>>>();

    // Icon + Title
    i16Point iconSize = _texHelper->get_size_texture("map_icon");
    _texHelper->display_texture("map_icon",_hudHelper->get_center_icon(), {0,0}, 1.f, 1.f, false, 0.f);

    std::string newStr = mapName;
    std::transform(newStr.begin(), newStr.end(), newStr.begin(),
        [](unsigned char c){
            return std::toupper(c);
        }
    );
    i16Point topLeft = _hudHelper->get_center_icon() - iconSize/2;

    _fontHelper->write_with_hershey_font(
        _renderer,
        {static_cast<int16_t>(topLeft.x + iconSize.x*1.20f), static_cast<int16_t>(topLeft.y + iconSize.y/2 - __Y_SIZE_FONT/2+1)},
        false,
        newStr,
        0.6f,
        1,
        (*_colorsUtils)[WHITE_COLOR],
        255
    );

    // Status Turn Hud
    _hudHelper->draw_status_hud(detectBoxes, nbPlayers, players, playerHelper->get_current_player());

    // Turn button  
    if(_hudHelper != nullptr){
        i16Point topLeftTurnButton = _hudHelper->get_size(TURN_BUTTON);
        i16Point sizeButton = _texHelper->get_size_texture("button_next_turn");
        
        _fontHelper->write_with_hershey_font(
            _renderer,
            (i16Point){static_cast<int16_t>(topLeftTurnButton.x+sizeButton.x/2),static_cast<int16_t>(topLeftTurnButton.y-20)},
            true,
            "Turn "+std::to_string(numTurn+1),
            0.6f,
            2,
            (*_colorsUtils)[HUD_BLACK],
            255
        );
    }

    detectBoxes->push_back(std::move(_hudHelper->draw_button("button_next_turn", TURN_BUTTON, false)));

    // Rewind button
    // detectBoxes->push_back(std::move(_hudHelper->draw_button("button_undo_clickable", REWIND_BUTTON, true)));

    // Stats bar
    _hudHelper->draw_stat_shop_panels(
        detectBoxes,
        playerHelper->get_player(playerHelper->get_current_player()), coinStock, totalUpKeep
    );

    if(_hudHelper->get_anim(CITY_SHOP) == _hudHelper->get_anim(CITY_STAT)){
        if(_cityStatAlreadyDisplay == NEED_TO_OPEN){
            _hudHelper->change_status(CITY_SHOP);
            _hudHelper->change_status(CITY_STAT);
            _cityStatAlreadyDisplay = OPEN;
        } else if(_cityStatAlreadyDisplay == NEED_TO_CLOSE){
            _hudHelper->change_status(CITY_SHOP);
            _hudHelper->change_status(CITY_STAT);
            _cityStatAlreadyDisplay = CLOSE;    
        }
    }

    // Terrain pourcentage bar
    _hudHelper->draw_pourcentage_bar(nbPlayers, std::move(pourcentage));

    // Status opponent city
    _hudHelper->draw_other_city_status((*_rayHexagon));

    // If we have a winner, draw the end game
    if(winner != nullptr){
        _hudHelper->draw_rounded_rect(0, 0, _screenWidth, _screenHeight, 1, (*_colorsUtils)[WHITE_COLOR], 100);
        _hudHelper->draw_end_game(detectBoxes, winner, playerHelper->get_num_turn()+1);

        std::unique_ptr<Box> ignoreBox = std::make_unique<Box>();
        ignoreBox->name = IGNORE;
        ignoreBox->coords = {(i16Point){0, 0}, (i16Point){static_cast<int16_t>(_screenWidth), static_cast<int16_t>(_screenHeight)}};
        detectBoxes->push_back(std::move(ignoreBox));
    }

    return detectBoxes;
}


std::tuple<bool, iPoint, iPoint, bool, bool> SdlWrapper::process_input(
    std::unique_ptr<std::vector<std::unique_ptr<Box>>> boxDetection,
    std::shared_ptr<ShoppingUnit> shoppingUnit, int currentGold
){
    auto lambda_click_inside_box = [](std::unique_ptr<Box> box, int clickX, int clickY){
        i16Point p1 = box->coords[0];
        i16Point p2 = box->coords[1];

        return (clickX >= p1.x && clickY >= p1.y && clickY <= p2.y && clickX <= p2.x);
    };


    auto lambda_create_shopping_unit = [&currentGold](std::shared_ptr<ShoppingUnit> unit, std::string texName, int cost){
        if(unit->tile != nullptr)
            return;

        if(unit->texName == texName){
            unit->texName = "",
            unit->cost = 0;
            return;
        }

        if(currentGold >= cost){
            unit->texName = texName;
            unit->cost = cost;
        }
    };

    iPoint click = {-1,-1};
    bool newTurn = false;
    bool rewind = false;
    bool gameLoopRun;
    bool endGame = false;

    SDL_Event event;
    iPoint mousePos;
    SDL_GetMouseState(&mousePos.x, &mousePos.y);

    while (SDL_PollEvent(&event)){
        if(event.type == SDL_QUIT){
            gameLoopRun = false;
            return std::make_tuple(gameLoopRun, click, mousePos, newTurn, rewind);
        }
        else if(event.type == SDL_MOUSEBUTTONDOWN){
            // Process click in boxes (buttons)
            bool boxClicked = false;
            for(std::vector<std::unique_ptr<Box>>::iterator it = boxDetection->begin(); it != boxDetection->end(); ++it){ 
                BoxName name = (*it)->name;
                bool isClicked = lambda_click_inside_box(std::move(*it), mousePos.x, mousePos.y);
                if(isClicked){
                    boxClicked = true;
                    _hudHelper->change_status(name);
                    
                    switch(name){
                        case TURN_BUTTON:
                            newTurn = true;
                            break;
                        case REWIND_BUTTON:
                            rewind = true;
                            break;
                        case CITY_SHOP:
                            _hudHelper->change_status(CITY_STAT);
                            click = {INT16_MIN, INT16_MIN};
                            break;
                        case SHOP_VILLAGER:
                            lambda_create_shopping_unit(shoppingUnit, "villager", __UNIT_VILLAGER_COST);
                            break;
                        case SHOP_PIKEMEN:
                            lambda_create_shopping_unit(shoppingUnit, "pikemen", __UNIT_PIKEMEN_COST);
                            break;
                        case SHOP_KNIGHT:
                            lambda_create_shopping_unit(shoppingUnit, "knight", __UNIT_KNIGHT_COST);
                            break;
                        case SHOP_HERO:
                            lambda_create_shopping_unit(shoppingUnit, "hero", __UNIT_HERO_COST);
                            break;
                        case SHOP_TOWER:{
                            lambda_create_shopping_unit(shoppingUnit, "tower", __UNIT_TOWER_COST);
                            break;
                        case QUIT_BUTTON:
                            gameLoopRun = false;
                            return std::make_tuple(gameLoopRun, (iPoint){-1,-1}, mousePos, false, false);
                            break;
                        }
                        default:
                            break;
                    }
                }
            }

            if(!boxClicked)
                click = mousePos;
        }
        else if(event.type == SDL_MOUSEWHEEL){ 
            if(event.wheel.y < 0){ // Mouse wheel go down
                if(_minZoomRayHexagon < (*_rayHexagon))
                    _texHelper->decrease_zoom(_rayStep);

                (*_rayHexagon) = std::max(_minZoomRayHexagon,static_cast<int16_t>((*_rayHexagon)-_rayStep));
            }

            if(event.wheel.y > 0){ // Mouse wheel go up
                if(_maxZoomRayHexagon > (*_rayHexagon))
                    _texHelper->increase_zoom(_rayStep);

                (*_rayHexagon) = std::min(_maxZoomRayHexagon,static_cast<int16_t>((*_rayHexagon)+_rayStep));
                
            }
        }
        else if(event.type == SDL_KEYDOWN){ 
            if(event.key.keysym.sym == SDLK_KP_MINUS){
                if(_minZoomRayHexagon < (*_rayHexagon))
                    _texHelper->decrease_zoom(_rayStep);

                (*_rayHexagon) = std::max(_minZoomRayHexagon,static_cast<int16_t>((*_rayHexagon)-_rayStep));
            }

            if(event.key.keysym.sym == SDLK_KP_PLUS){
                if(_maxZoomRayHexagon > (*_rayHexagon))
                    _texHelper->increase_zoom(_rayStep);

                (*_rayHexagon) = std::min(_maxZoomRayHexagon,static_cast<int16_t>((*_rayHexagon)+_rayStep));
            }
        } 
    }

    gameLoopRun = true;
    return std::make_tuple(gameLoopRun, click, mousePos, newTurn, rewind);
}

int16_t SdlWrapper::get_ray_hexa(){return (*_rayHexagon);}

uint SdlWrapper::get_screen_width(){return _screenWidth;}

uint SdlWrapper::get_screen_height(){return _screenHeight;}

void SdlWrapper::destroy_window(){
    _texHelper->free_all();

    IMG_Quit();
    SDL_Quit();
}