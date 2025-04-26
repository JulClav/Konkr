#include "SdlWrapper.hpp"

/////////////////////////////////////////////////////////////////////////
////////////////////////        SdlWrapper       ////////////////////////
/////////////////////////////////////////////////////////////////////////

SdlWrapper::SdlWrapper(uint width, uint height, int8_t nbOfPlayer){
    if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
        std::cout<<"error initializing SDL: "<<SDL_GetError()<<std::endl;
    }

    if (!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG)) {
        SDL_Log("IMG_Init failed: %s", IMG_GetError());
    }
    
    _window = nullptr;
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
        {NO_LAND, {75,50,52}},
        {NO_LAND_HIGHLIGHT, {75,50,52}},
        {COLOR1, {0,142,0}}, // GREEN
        {COLOR1_UNCONNECTED, {0,107,0}},
        {COLOR1_HIGHLIGHT, {242,255,0}},
        {COLOR2, {226,110,75}}, // RED
        {COLOR2_UNCONNECTED, {170, 83, 56}},
        {COLOR2_HIGHLIGHT, {255,179,137}},
        {COLOR3, {244,188,81}}, // YELLOW
        {COLOR3_UNCONNECTED, {183, 141, 61}},
        {COLOR3_HIGHLIGHT, {251,243,136}},
        {COLOR4, {90,218,39}},  // LIGHT_GREEN
        {COLOR4_UNCONNECTED, {68, 164, 29}},
        {COLOR4_HIGHLIGHT, {144,255,97}},
    };
 
    _hudHelper = std::make_unique<HudHelper>(_colorsUtils, _texHelper, nbOfPlayer, _screenWidth, _screenHeight);
    (*_animClock) = -1;
    (*_rayHexagon) = 50;
}


void SdlWrapper::init_window(){
    // Initialize attributs
    _window = SDL_CreateWindow("Konkr CPP - JxA", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, _screenWidth, _screenHeight, SDL_WINDOW_SHOWN | SDL_WINDOW_ALLOW_HIGHDPI);
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1");
    _renderer = SDL_CreateRenderer(_window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    SDL_RenderSetLogicalSize(_renderer, _screenWidth, _screenHeight);

    _texHelper->load_all(_renderer);
    _polyHelper = std::make_unique<PolyHelper>(_renderer, _animClock, _texHelper, _rayHexagon, _colorsUtils);
}


std::shared_ptr<std::vector<std::unique_ptr<Box>>> SdlWrapper::draw_huds(
    std::shared_ptr<PlayerHelper> playerHelper, std::unique_ptr<std::vector<float>> pourcentage, std::string mapName, bool drawStatHud
)
{   
    int8_t nbPlayers = playerHelper->get_nb_players();
    std::shared_ptr<std::vector<std::shared_ptr<Player>>> players = playerHelper->get_players();
    long int numTurn = playerHelper->get_num_turn();
    std::shared_ptr<std::vector<std::unique_ptr<Box>>> detectBoxes = std::make_shared<std::vector<std::unique_ptr<Box>>>();

    // Icon + Title
    i16Point iconSize = _texHelper->get_size_texture("map_icon");
    _texHelper->display_texture(_renderer,"map_icon",_hudHelper->get_center_icon(), {0,0}, 1.f, 1.f, false, 0.f);

    std::string newStr = mapName;
    std::transform(newStr.begin(), newStr.end(), newStr.begin(),
        [](unsigned char c){
            return std::toupper(c);
        }
    );
    i16Point topLeft = _hudHelper->get_center_icon() - iconSize/2;

    write_with_hershey_font(
        {static_cast<int16_t>(topLeft.x + iconSize.x*1.20f), static_cast<int16_t>(topLeft.y + iconSize.y/2 - __Y_SIZE_FONT/2+1)},
        false,
        newStr,
        0.6f,
        1,
        WHITE_COLOR,
        255
    );

    // Status Turn Hud
    detectBoxes->push_back(std::move(_hudHelper->draw_status_hud(_renderer, nbPlayers, players)));

    // Turn button  
    if(_hudHelper != nullptr){
        i16Point topLeftTurnButton = _hudHelper->get_size(TURN_BUTTON);
        i16Point sizeButton = _texHelper->get_size_texture("button_next_turn");
        
        write_with_hershey_font(
            (i16Point){static_cast<int16_t>(topLeftTurnButton.x+sizeButton.x/2),static_cast<int16_t>(topLeftTurnButton.y-20)},
            true,
            "Turn "+std::to_string(numTurn+1),
            0.6f,
            2,
            HUD_BLACK,
            255
        );
    }

    detectBoxes->push_back(std::move(_hudHelper->draw_button(_renderer, "button_next_turn", TURN_BUTTON, false)));

    // Rewind button
    detectBoxes->push_back(std::move(_hudHelper->draw_button(_renderer, "button_undo_clickable", REWIND_BUTTON, true)));

    // Stats bar
    std::vector<std::unique_ptr<Box>> statBarBoxes = _hudHelper->draw_city_stat(_renderer, playerHelper->get_player(playerHelper->get_current_player()));
    for(std::vector<std::unique_ptr<Box>>::iterator it = statBarBoxes.begin(); it != statBarBoxes.end(); ++it){
        detectBoxes->push_back(std::move((*it)));
    }

    if(_cityStatAlreadyDisplay == NEED_TO_OPEN){
        _hudHelper->change_status(CITY_SHOP);
        _hudHelper->change_status(CITY_STAT);
        _cityStatAlreadyDisplay = OPEN;        
    } else if(_cityStatAlreadyDisplay == NEED_TO_CLOSE){
        _hudHelper->change_status(CITY_SHOP);
        _hudHelper->change_status(CITY_STAT);
        _cityStatAlreadyDisplay = CLOSE;    
    }

    // Terrain pourcentage bar
    _hudHelper->draw_pourcentage_bar(_renderer, nbPlayers, std::move(pourcentage));

    return detectBoxes;
}


void SdlWrapper::write_with_hershey_font(i16Point coords, bool isCoordTheCenter, std::string message, float sizeFactor, int thickness, ColorEnum color, uint8_t alpha){
    // Compute width of the message
    int16_t widthMessage = 0;
    for(int i=0; i<message.size(); i++){
        const char letter = message[i];
        int8_t space = _fontHelper->get_space(letter);
        widthMessage += space;
    }

    i16Point size = {widthMessage, __Y_SIZE_FONT};
    size = {static_cast<int16_t>(size.x*sizeFactor), static_cast<int16_t>(size.y*sizeFactor)};
    i16Point topLeft = isCoordTheCenter?(coords - size/2):coords;

    // Write each letter
    int spaceOffset = 0;
    for(int i=0; i<message.size(); i++){
        const char letter = message[i];
        std::unique_ptr<i8PointVector> vertices = _fontHelper->get_letter(letter);

        if(vertices->size() != 0)
            for(i8PointVector::iterator it = vertices->begin(); it != vertices->end()-1; ++it){
                i8Point p1 = *it; i8Point p2 = *std::next(it);
                //std::cout << "p1 (" << std::to_string(p1.x) << "," << std::to_string(p1.y) << ") | p2 (" << std::to_string(p2.x) << "," << std::to_string(p2.y) << ")" << std::endl;
                
                if(!((p1.x == -1 && p1.y == -1) || (p2.x == -1 && p2.y == -1))) // Skip if x=-1 or y=-1 => Pen up
                    thickLineRGBA(
                        _renderer,
                        static_cast<int>(p1.x*sizeFactor + spaceOffset + topLeft.x), // p1.x
                        static_cast<int>((size.y-p1.y*sizeFactor) + topLeft.y),      // p1.y
                        static_cast<int>(p2.x*sizeFactor + spaceOffset + topLeft.x), // p2.x
                        static_cast<int>((size.y-p2.y*sizeFactor) + topLeft.y),      // p2.y
                        thickness,                  // thickness
                        (*_colorsUtils)[color][0],  // r
                        (*_colorsUtils)[color][1],  // g
                        (*_colorsUtils)[color][2],  // b
                        alpha                       // a
                    );
            }

        spaceOffset += static_cast<int>(_fontHelper->get_space(letter)*sizeFactor);
    }
}


RtnInputs SdlWrapper::process_input(std::unique_ptr<std::vector<std::unique_ptr<Box>>> boxDetection){
    auto lambda_click_inside_box = [](std::unique_ptr<Box> box, int clickX, int clickY){
        i16Point p1 = box->coords[0];
        i16Point p2 = box->coords[1];

        return (clickX >= p1.x && clickY >= p1.y && clickY <= p2.y && clickX <= p2.x);
    };

    RtnInputs rtn;
    rtn.click = {-1,-1};
    rtn.newTurn = false;
    rtn.rewind = false;

    SDL_Event event;
    while (SDL_PollEvent(&event)){
        if(event.type == SDL_QUIT){
            rtn.gameLoopRun = false;
            return rtn;
        }
        else if(event.type == SDL_MOUSEBUTTONDOWN){
            // Process click in boxes (buttons)
            int x, y;
            SDL_GetMouseState(&x, &y);
            bool boxClicked = false;
            for(std::vector<std::unique_ptr<Box>>::iterator it = boxDetection->begin(); it != boxDetection->end(); ++it){ 
                BoxName name = (*it)->name;
                bool isClicked = lambda_click_inside_box(std::move(*it), x, y);
                if(isClicked){
                    boxClicked = true;
                    _hudHelper->change_status(name);
                    
                    switch(name){
                        case TURN_BUTTON:
                            rtn.newTurn = true;
                            break;
                        case REWIND_BUTTON:
                            rtn.rewind = true;
                        case CITY_SHOP:
                            _hudHelper->change_status(CITY_STAT);
                        default:
                            break;
                    }
                }
            }

            if(!boxClicked)
                rtn.click = {x,y};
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

    rtn.gameLoopRun = true;
    return rtn;
}

int16_t SdlWrapper::get_ray_hexa(){return (*_rayHexagon);}

uint SdlWrapper::get_screen_width(){return _screenWidth;}

uint SdlWrapper::get_screen_height(){return _screenHeight;}

void SdlWrapper::destroy_window(){
    SDL_DestroyRenderer(_renderer);
    SDL_DestroyWindow(_window);

    _texHelper->free_all();

    IMG_Quit();
    SDL_Quit();
}