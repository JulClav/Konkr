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
}


void SdlWrapper::init_window(){
    // Initialize attributs
    _window = SDL_CreateWindow("Konkr CPP - JxA", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, _screenWidth, _screenHeight, SDL_WINDOW_SHOWN | SDL_WINDOW_ALLOW_HIGHDPI);
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1");
    _renderer = SDL_CreateRenderer(_window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    SDL_RenderSetLogicalSize(_renderer, _screenWidth, _screenHeight);

    _texHelper->load_all(_renderer);
}


void SdlWrapper::draw_poly_vertices(std::unique_ptr<i16PointVector> vertices, std::vector<uint8_t> color, uint8_t alpha){
    std::vector<int16_t> vx;
    std::vector<int16_t> vy;

    std::for_each(vertices->begin(),vertices->end(),[&vx, &vy](i16Point p){
        //std::cout<<"(x,y) -> ("<<p.x<<","<<p.y<<")"<<std::endl;
        vx.push_back(p.x);
        vy.push_back(p.y);
    });

    filledPolygonRGBA(_renderer,vx.data(),vy.data(),vx.size(),color[0],color[1],color[2],alpha);
}


void SdlWrapper::construct_interpolation(i16Point p1, i16Point p2, std::unique_ptr<i16PointVector>& vertices, float factorVect){
    vect vectHalfP1P3 = {static_cast<int16_t>((p2.x-p1.x)*factorVect),static_cast<int16_t>((p2.y-p1.y)*factorVect)};
    i16Point pHalf = {static_cast<int16_t>(vectHalfP1P3.x + p1.x),static_cast<int16_t>(vectHalfP1P3.y + p1.y)}; // Center of the edge between p1 and p3
    
    vect vectOrtho = {static_cast<int16_t>(-vectHalfP1P3.y),vectHalfP1P3.x}; // vect orthogonal of the factorVect*vector p1p3
    // Displacement of pHalf
    pHalf.x += vectOrtho.x * _radiusHalfCircle;
    pHalf.y += vectOrtho.y * _radiusHalfCircle;

    for(double t=0.f;t<=1.f;t+=0.2f){
        i16Point p12 = {static_cast<int16_t>((1-t)*p1.x + t*pHalf.x) , static_cast<int16_t>((1-t)*p1.y + t*pHalf.y)};
        i16Point p23 = {static_cast<int16_t>((1-t)*pHalf.x + t*p2.x) , static_cast<int16_t>((1-t)*pHalf.y + t*p2.y)};
        i16Point p123 = {static_cast<int16_t>((1-t)*p12.x + t*p23.x) , static_cast<int16_t>((1-t)*p12.y + t*p23.y)};
        vertices->push_back(p123);
    }
}


void SdlWrapper::draw_units(std::shared_ptr<Unit> unit, i16Point centroid, bool turnBandit){
    UT object = unit->get_type();

    switch(object){
        case UT::EMPTY:
            break;
        case UT::ERR:
            break;
        case UT::BANDIT:
            _texHelper->display_texture(_renderer, "bandit", centroid, {0.f,-0.25f}, 0.9f, 0.9f, true, 0.5f);
            break;
        case UT::CAMP:
            _texHelper->display_texture(_renderer, "bandit_camp", centroid, {0,-0.15f}, 0.8f, 0.8f, true, 0.55f);
            break;
        case UT::CITY:
            _texHelper->display_texture(_renderer, "city_hall_lvl1", centroid, {0,-0.15f}, 0.8f, 0.8f, true, 0.55f);
            break;
        case UT::TOWER:
            _texHelper->display_texture(_renderer, "tower", centroid, {0,-0.15f}, 0.8f, 0.8f, true, 1.f);
            break;
        case UT::SUBJECTS: {
            int16_t strength = unit->get_strength();
            int16_t yAnimOffset = 0;

            // Animation if the unit didn't already move
            if(unit->get_move()){
                std::shared_ptr<UnitSubjects> unitSubject = std::dynamic_pointer_cast<UnitSubjects>(unit);
                yAnimOffset = unitSubject->get_anim_pos();

                if(!_animClock){
                    int8_t dir = unitSubject->get_anim_dir();

                    int16_t step = (yAnimOffset >= __ANIM_UNITS_MAX_OFFSET)?__ANIM_UNITS_STEP_GENTLE:__ANIM_UNITS_STEP;

                    if(dir)
                        yAnimOffset += step;
                    else
                        yAnimOffset -= step;

                    if(yAnimOffset >= __ANIM_UNITS_MAX_OFFSET_GENTLE || yAnimOffset <= 0)
                        unitSubject->change_anim_dir();
                    
                    unitSubject->set_anim_pos(yAnimOffset);
                }
            } 

            switch(strength){
                case 1:
                    _texHelper->display_texture(_renderer, "villager", {centroid.x,centroid.y-yAnimOffset}, {0.f,-0.25f}, 0.85f, 0.85f, true, 0.65f);
                    break;
                case 2:
                    _texHelper->display_texture(_renderer, "pikemen", {centroid.x,centroid.y-yAnimOffset}, {0.f,-0.25f}, 0.80f, 0.80f, true, 0.68f);
                    break;
                case 3:
                    _texHelper->display_texture(_renderer, "knight", {centroid.x,centroid.y-yAnimOffset}, {0.f,-0.25f}, 0.80f, 0.80f, true, 0.68f);
                    break;
                case 4:
                    _texHelper->display_texture(_renderer, "hero", {centroid.x,centroid.y-yAnimOffset}, {0.f,-0.25f}, 0.80f, 0.80f, true, 0.68f);
                    break;
                default:
                    std::cerr << "SdlWrapper::draw_units -> Try to display a unit with a strength not in [1,4]." << std::endl;
                    break;
            }

            // Icon wtf if the unit will insurgents next turn
            if(turnBandit)
                _texHelper->display_texture(_renderer, "wtf", {centroid.x,centroid.y-yAnimOffset}, {0.8f,-1.3f}, 0.70f, 0.70f, true, 0.375f);
            break;
        }
        default:
            break;
    };
}


std::unique_ptr<i16PointVector> SdlWrapper::compute_vertices(
    std::unique_ptr<vecShrTile> neighbours, bool drawBackground, ColorEnum color,
    i16Point centroid, std::unique_ptr<i16PointVector> verticesConstruct
)
{
    // Compute vertices for the half sphere shape on the edges of the hexagon (to make look it rounder)
    std::unique_ptr<i16PointVector> verticesHalfSphere = std::make_unique<i16PointVector>();

    int i=0;
    for(i16PointVector::iterator it = verticesConstruct->begin(); it!=verticesConstruct->end(); ++it,i++){
        i16Point p1 = *it; i16Point p2 = *(std::next(it) == verticesConstruct->end() ? verticesConstruct->begin() : std::next(it));

        i16Point centroidNeighbourI = (*neighbours)[i]->get_centroid();
        ColorEnum typeNeighbourI = (*neighbours)[i]->get_color();
        i16Point centroidNeighbourII = (*neighbours)[(i+1)%6]->get_centroid();
        ColorEnum typeNeighbourII = (*neighbours)[(i+1)%6]->get_color();
        
        // Interpolation to make borders more round if the neighbour next to the edge p1p2 is transparent
        if(typeNeighbourI == EMPTY || (typeNeighbourI != color && !drawBackground)){
            construct_interpolation(p1, p2, verticesHalfSphere, 0.5f);
            verticesHalfSphere->push_back(p2);
        }

        // Need to connect the vertex to the neighbours if same colors
        if(typeNeighbourII == color || (drawBackground && typeNeighbourII != EMPTY)){

            // The vertex is surrounded by related neighbours
            if(typeNeighbourI == color || (drawBackground && typeNeighbourI != EMPTY)){
                vect vectToCentroidI = (centroidNeighbourI - centroid)/5;
                vect vectToCentroidII = (centroidNeighbourII - centroid)/5;

                i16Point p = p2 + vectToCentroidI + vectToCentroidII;
                verticesHalfSphere->push_back(p);
            } 

            // The vertex is surrounded by a unrelated neighhbour and a related neighbour (anticlockwise)
            else{
                vect vectToCentroidII = (centroidNeighbourII - p2)/3;

                i16Point p = p2 + vectToCentroidII;
                verticesHalfSphere->push_back(p);
            }
        }

        // The vertex is surrounded by a related neighhbour and a unrelated neighbour (anticlockwise)
        if((typeNeighbourI == color && typeNeighbourII != color) || (typeNeighbourI != EMPTY && typeNeighbourII == EMPTY && drawBackground)){
            vect vectToCentroidI = (centroidNeighbourI - p2)/3;

            i16Point p = p2 + vectToCentroidI;
            verticesHalfSphere->push_back(p);
            verticesHalfSphere->push_back(p2);
        }
    }

    return std::move(verticesHalfSphere);
}


void SdlWrapper::draw_poly(shrTile tile, DrawType drawType, DrawTypeLocation location, std::unique_ptr<vecShrTile> neighbours)
{
    bool drawBackground = (location == DRAW_PERSPECTIVE);
    ColorEnum color = tile->get_color();
    ColorEnum colorFinal;

    bool drawUnit = false;
    bool highlight = tile->get_highlight();
    bool connectedToCityHall = tile->get_connected();

    int16_t shrinkNb;
    if(highlight && drawType == DRAW_NORMAL)
        shrinkNb = _rayHexagon*0.25f;
    else
        shrinkNb = _rayHexagon*0.10f;
    int16_t adj = _rayHexagon * cos(M_PI/6) - shrinkNb;
    int16_t opp = _rayHexagon * sin(M_PI/6) * sqrt(3)/2.f - shrinkNb;
    int16_t yRay = _rayHexagon*sqrt(3)/2.f - shrinkNb;
    i16Point centroid = tile->get_centroid();
    int16_t yBackgroundOffset = 0;

    switch(location){
        case DRAW_PERSPECTIVE:
            yBackgroundOffset = yRay/5.f;
            break;
        default:
            break;
    }

    switch(drawType){
        case DRAW_BACK:
            colorFinal = MUD;
            yBackgroundOffset = yRay/5.f;
            break;
        case DRAW_NORMAL:{
            colorFinal = color;
            drawUnit = true;

            if(highlight)
                colorFinal = static_cast<ColorEnum>(color+1);
            else if(!connectedToCityHall)
                colorFinal = static_cast<ColorEnum>(color+2);
            break;
        }
        case DRAW_BORDER_W:{
            colorFinal = WAWE_BORDER_TILE;
            yBackgroundOffset += 2;
            break;
        }
        case DRAW_BORDER_B:{
            colorFinal = BLACK_BORDER_TILE;
            yBackgroundOffset += 2;
            break;
        }
        case DRAW_HIGHLIGHT:
            colorFinal = color;
            break;
    }
    

    // Compute vertices of the hexagon
    int16_t yCenter = centroid.y + yBackgroundOffset;
    std::unique_ptr<i16PointVector> verticesConstruct = std::make_unique<i16PointVector>(
        std::initializer_list<i16Point>{ // Render from the one in the south of the hexagon, then anti-clockwise
            {               /*x*/ centroid.x, /*y*/ static_cast<int16_t>(yCenter+yRay)},
            {static_cast<int16_t>(centroid.x+adj) , static_cast<int16_t>(yCenter+opp)},
            {static_cast<int16_t>(centroid.x+adj) , static_cast<int16_t>(yCenter-opp)},
            {                     centroid.x      , static_cast<int16_t>(yCenter-yRay)},
            {static_cast<int16_t>(centroid.x-adj) , static_cast<int16_t>(yCenter-opp)},
            {static_cast<int16_t>(centroid.x-adj) , static_cast<int16_t>(yCenter+opp)}
        }
    );

    if(neighbours->size() != verticesConstruct->size()){
        std::cerr << "SdlWrapper::draw_poly : The list of neighbours isn't equal to 6 but to "<< neighbours->size() << "." << std::endl;
        exit(1);
    }

    // Draw the hexagon
    std::unique_ptr<i16PointVector> newVertices = compute_vertices(std::move(neighbours), drawBackground, color, centroid, std::move(verticesConstruct));
    draw_poly_vertices(std::move(newVertices), (*_colorsUtils)[colorFinal], 255);

    // Draw units on the hexagon
    std::shared_ptr<Unit> unit = tile->get_unit();

    if(drawUnit && unit != nullptr)
        draw_units(unit, centroid, tile->turn_bandit());
}


std::shared_ptr<std::vector<std::unique_ptr<Box>>> SdlWrapper::draw_huds(
    int8_t nbPlayers, std::shared_ptr<std::vector<std::shared_ptr<Player>>> players, long int numTurn,
    std::unique_ptr<std::vector<float>> pourcentage, std::string mapName
)
{   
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
                    _hudHelper->changeStatus(name);
                    
                    switch(name){
                        case TURN_BUTTON:
                            rtn.newTurn = true;
                            break;
                        case REWIND_BUTTON:
                            rtn.rewind = true;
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
                if(_minZoomRayHexagon < _rayHexagon)
                    _texHelper->decrease_zoom(_rayStep);

                _rayHexagon = std::max(_minZoomRayHexagon,static_cast<int16_t>(_rayHexagon-_rayStep));
            }

            if(event.wheel.y > 0){ // Mouse wheel go up
                if(_maxZoomRayHexagon > _rayHexagon)
                    _texHelper->increase_zoom(_rayStep);

                _rayHexagon = std::min(_maxZoomRayHexagon,static_cast<int16_t>(_rayHexagon+_rayStep));
                
            }
        }
        else if(event.type == SDL_KEYDOWN){ 
            if(event.key.keysym.sym == SDLK_KP_MINUS){
                if(_minZoomRayHexagon < _rayHexagon)
                    _texHelper->decrease_zoom(_rayStep);

                _rayHexagon = std::max(_minZoomRayHexagon,static_cast<int16_t>(_rayHexagon-_rayStep));
            }

            if(event.key.keysym.sym == SDLK_KP_PLUS){
                if(_maxZoomRayHexagon > _rayHexagon)
                    _texHelper->increase_zoom(_rayStep);

                _rayHexagon = std::min(_maxZoomRayHexagon,static_cast<int16_t>(_rayHexagon+_rayStep));
            }
        } 
    }

    rtn.gameLoopRun = true;
    return rtn;
}

int16_t SdlWrapper::get_ray_hexa(){return _rayHexagon;}

uint SdlWrapper::get_screen_width(){return _screenWidth;}

uint SdlWrapper::get_screen_height(){return _screenHeight;}

void SdlWrapper::destroy_window(){
    SDL_DestroyRenderer(_renderer);
    SDL_DestroyWindow(_window);

    _texHelper->free_all();

    IMG_Quit();
    SDL_Quit();
}