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
    
    _window = nullptr;
    _screenWidth = width;
    _screenHeight = height;

    _colorsUtils = std::make_shared<std::map<ColorEnum, std::vector<uint8_t>>>();

    (*_colorsUtils) = {
        {EMPTY, {51,125,160}},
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
        {COLOR1_HIGHLIGHT, {242,255,0}},
        {COLOR2, {226,110,75}}, // RED
        {COLOR2_HIGHLIGHT, {255,179,137}},
        {COLOR3, {244,188,81}}, // YELLOW
        {COLOR3_HIGHLIGHT, {251,243,136}},
        {COLOR4, {90,218,39}},  // LIGHT_GREEN
        {COLOR4_HIGHLIGHT, {144,255,97}}
    };

    _texHelper = std::make_shared<TextureHelper>();
    _hudHelper = std::make_unique<HudDrawer>(_colorsUtils,_texHelper);
}

SdlWrapper::~SdlWrapper(){
    destroy_window();
}

void SdlWrapper::init_window(){
    // Initialize attributs
    _window = SDL_CreateWindow("Konkr CPP - JxA", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, _screenWidth, _screenHeight, SDL_WINDOW_SHOWN | SDL_WINDOW_ALLOW_HIGHDPI);
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1");
    _renderer = SDL_CreateRenderer(_window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    SDL_RenderSetLogicalSize(_renderer, _screenWidth, _screenHeight);

    _texHelper->load_all(_renderer);
}


void SdlWrapper::draw_poly_vertices(std::unique_ptr<vectori16Point> vertices, std::vector<uint8_t> color, uint8_t alpha){
    std::vector<int16_t> vx;
    std::vector<int16_t> vy;

    std::for_each(vertices->begin(),vertices->end(),[&vx, &vy](i16Point p){
        //std::cout<<"(x,y) -> ("<<p.x<<","<<p.y<<")"<<std::endl;
        vx.push_back(p.x);
        vy.push_back(p.y);
    });

    filledPolygonRGBA(_renderer,vx.data(),vy.data(),vx.size(),color[0],color[1],color[2],alpha);
}


void SdlWrapper::construct_interpolation(i16Point p1, i16Point p2, std::unique_ptr<vectori16Point>& vertices, float factorVect){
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


void SdlWrapper::draw_tile_object(std::shared_ptr<Unit> unit, i16Point centroid){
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

            switch(strength){
                case 1:
                    _texHelper->display_texture(_renderer, "villager", centroid, {0.f,-0.25f}, 0.9f, 0.9f, true, 0.5f);
                    break;
                case 2:
                    _texHelper->display_texture(_renderer, "pikemen", centroid, {0.f,-0.25f}, 0.9f, 0.9f, true, 0.5f);
                    break;
                case 3:
                    _texHelper->display_texture(_renderer, "knight", centroid, {0.f,-0.25f}, 0.9f, 0.9f, true, 0.5f);
                    break;
                case 4:
                    _texHelper->display_texture(_renderer, "hero", centroid, {0.f,-0.25f}, 0.9f, 0.9f, true, 0.5f);
                    break;
                default:
                    std::cerr << "SdlWrapper::draw_tile_object -> Try to display a unit with a strength not in [1,4]." << std::endl;
                    break;
            }
            break;
        }
        default:
            break;
    };
}


void SdlWrapper::draw_poly(i16Point centroid, ColorEnum color, uint8_t alpha, std::unique_ptr<vecShrTile> neighbours, TileType tileType, std::shared_ptr<Unit> unit){
    bool drawBackground = (tileType == TILE_BACKGROUND || tileType == TILE_BACK_BORDER);
    // Compute vertices of the hexagon
    int16_t shrinkNb = _rayHexagon*((tileType == TILE_SHRINK)?0.25f:0.1f);
    if(tileType == TILE_BACK_BORDER){
        shrinkNb = _rayHexagon*0.11f;
    }
    int16_t adj = _rayHexagon * cos(M_PI/6) - shrinkNb;
    int16_t opp = _rayHexagon * sin(M_PI/6) * sqrt(3)/2.f - shrinkNb;
    int16_t yRay = _rayHexagon*sqrt(3)/2.f - shrinkNb;

    int16_t yBackgroundOffset = (drawBackground)?((tileType == TILE_BACK_BORDER)?(yRay/5.f+2):(yRay/5.f)):((tileType == TILE_BORDER)?2:0);
    int16_t yCenter = centroid.y + yBackgroundOffset;

    std::unique_ptr<vectori16Point> verticesConstruct = std::make_unique<vectori16Point>(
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

    // Compute vertices for the half sphere shape on the edges of the hexagon (to make look it rounder)
    std::unique_ptr<vectori16Point> verticesHalfSphere = std::make_unique<vectori16Point>();
    
    int i=0;
    for(vectori16Point::iterator it = verticesConstruct->begin(); it!=verticesConstruct->end(); ++it,i++){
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

    // Draw the hexagon
    draw_poly_vertices(
        std::move(verticesHalfSphere),
        (*_colorsUtils)[(tileType == TILE_HIGHLIGHT)?(static_cast<ColorEnum>(color+1)):((tileType == TILE_BORDER)?BLACK_BORDER_TILE:((tileType == TILE_BACK_BORDER)?WAWE_BORDER_TILE:color))]
        ,alpha
    );

    // Draw assets on the hexagon
    if((tileType == TILE_NORMAL || tileType == TILE_SHRINK) && unit != nullptr)
        draw_tile_object(unit, centroid);
}


void SdlWrapper::clear_renderer(ColorEnum color){
    // Draw the ocean in the background
    SDL_SetRenderDrawColor(_renderer,(*_colorsUtils)[color][0],(*_colorsUtils)[color][1],(*_colorsUtils)[color][2],255);
    SDL_RenderClear(_renderer);
}


void SdlWrapper::update_renderer(){
    SDL_RenderPresent(_renderer);
}


RtnInputs SdlWrapper::process_input(std::unique_ptr<std::vector<std::unique_ptr<vectori16Point>>> boxDetection){
    auto lambda_click_inside_box = [](std::unique_ptr<vectori16Point> box, int clickX, int clickY){
        i16Point p1 = (*box)[0];
        i16Point p2 = (*box)[1];

        return (clickX >= p1.x && clickY >= p1.y && clickY <= p2.y && clickX <= p2.x);
    };

    RtnInputs rtn;
    rtn.click = {-1,-1};

    SDL_Event event;
    while (SDL_PollEvent(&event)){
        if(event.type == SDL_QUIT){
            rtn.gameLoopRun = false;
            return rtn;
        }
        else if(event.type == SDL_MOUSEBUTTONDOWN){
            int x, y;
            SDL_GetMouseState(&x, &y);
            bool boxClicked = false;
            for(std::vector<std::unique_ptr<vectori16Point>>::iterator it = boxDetection->begin(); it != boxDetection->end(); ++it){ 
                bool isClicked = lambda_click_inside_box(std::move(*it), x, y);
                if(isClicked){
                    std::cout << "click detect" << std::endl;
                    boxClicked = true;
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


/////////////////////////////////////////////////////////////////////////
////////////////////////       HudDrawer       //////////////////////////
/////////////////////////////////////////////////////////////////////////

std::unique_ptr<vectori16Point> HudDrawer::draw_status_hud(SDL_Renderer* renderer, int8_t nbOfPlayer, std::shared_ptr<std::vector<std::shared_ptr<Player>>> players){
    int16_t widthB1  = _blackBorder.x + _brownBorder.x*2 + _sizeHud.x;
    int16_t heightB1 = _blackBorder.y*2 + _brownBorder.y + (_sizeHud.y+_brownBorder.y)*nbOfPlayer;
    int16_t pxB1 = _posHuds.x;
    int16_t pyB1 = _posHuds.y;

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
    int16_t pxHud = _posHuds.x + _brownBorder.x;
    
    std::vector<uint8_t> color = (*_colorsUtils)[HUD_BACK_BRIGHT];

    for(int id=0; id<players->size(); ++id){
        int16_t pyHud = _posHuds.y + _blackBorder.y + id*(_sizeHud.y+_brownBorder.y) + _brownBorder.y;
        draw_rounded_rect(renderer, pxHud, pyHud, _sizeHud.x, _sizeHud.y, 5, color, 255);
    }

    std::unique_ptr<vectori16Point> detectZone = std::make_unique<vectori16Point>();
    (*detectZone) = {
        {static_cast<int16_t>(pxButton+_brownBorder.x), static_cast<int16_t>(pyB2+_brownBorder.y)}, 
        {static_cast<int16_t>(pxButton+_brownBorder.x+widthButton3), static_cast<int16_t>(pyB2+_brownBorder.y+heightButton3)}
    };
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