#include "SdlWrapper.hpp"

SdlWrapper::SdlWrapper(uint width, uint height){
    if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
        std::cout<<"error initializing SDL: "<<SDL_GetError()<<std::endl;
    }
    
    _window = nullptr;
    _screenWidth = width;
    _screenHeight = height;

    _colorsUtils = {
        {EMPTY, {51,125,160}},
        {PLAYER_CONNECTED, {0,142,0}},
        {PLAYER_NO_CONNECTED, {0,113,0}},
        {MUD, {83,60,62}},
        {HIGHLIGHT, {242,255,0}}
    };
    return;
}

SdlWrapper::~SdlWrapper(){
    destroy_window();
}

void SdlWrapper::init_window(){
    // Initialize attributs
    _window = SDL_CreateWindow("Konkr CPP - JxA", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, _screenWidth, _screenHeight, SDL_WINDOW_SHOWN);
    _renderer = SDL_CreateRenderer(_window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    return;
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


void SdlWrapper::draw_poly(i16Point centroid, ColorEnum color, uint8_t alpha, std::unique_ptr<vecShrTile> neighbours, TileType tileType){
    bool drawBackground = (tileType == TILE_BACKGROUND);
    // Compute vertices of the hexagon
    int16_t shrinkNb = _rayHexagon*((tileType == TILE_SHRINK)?(0.17f):0.12f);
    int16_t adj = _rayHexagon * cos(M_PI/6) - shrinkNb;
    int16_t opp = _rayHexagon * sin(M_PI/6) * sqrt(3)/2.f - shrinkNb;
    int16_t yRay = _rayHexagon*sqrt(3)/2.f - shrinkNb;

    int16_t yBackgroundOffset = (drawBackground)?yRay/5.f:0;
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
        if(typeNeighbourII == color || (typeNeighbourII != EMPTY && drawBackground)){

            // The vertex is surrounded by related neighbours
            if(typeNeighbourI == color){
                vect vectToCentroidI = (centroidNeighbourI - centroid)/5;
                vect vectToCentroidII = (centroidNeighbourII - centroid)/5;

                i16Point p = p2 + vectToCentroidI + vectToCentroidII;
                verticesHalfSphere->push_back(p);
            } 

            // The vertex is surrounded by a unrelated neighhbour and a related neighbour (anticlockwise)
            else{
                vect vectToCentroidII = (centroidNeighbourII - p2)/4;

                i16Point p = p2 + vectToCentroidII;
                verticesHalfSphere->push_back(p);
            }

        }

        // The vertex is surrounded by a related neighhbour and a unrelated neighbour (anticlockwise)
        if((typeNeighbourI == color && typeNeighbourII != color) || (typeNeighbourI != EMPTY && drawBackground)){
            vect vectToCentroidI = (centroidNeighbourI - p2)/4;

            i16Point p = p2 + vectToCentroidI;
            verticesHalfSphere->push_back(p);
            verticesHalfSphere->push_back(p2);
        }
    } 
    
    // Draw the hexagon
    draw_poly_vertices(std::move(verticesHalfSphere),_colorsUtils[(tileType == TILE_HIGHLIGHT)?HIGHLIGHT:color],alpha);
}


void SdlWrapper::clear_renderer(ColorEnum color){
    // Draw the ocean in the background
    SDL_SetRenderDrawColor(_renderer,_colorsUtils[color][0],_colorsUtils[color][1],_colorsUtils[color][2],255);
    SDL_RenderClear(_renderer);
}


void SdlWrapper::update_renderer(){
    SDL_RenderPresent(_renderer);
}


RtnInputs SdlWrapper::process_input(){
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
            rtn.click = {x,y};
        }
        else if(event.type == SDL_MOUSEWHEEL){ 
            if(event.wheel.y < 0){ // Mouse wheel go down
                _rayHexagon = std::max(_minZoomRayHexagon,static_cast<int16_t>(_rayHexagon-_rayStep));
            }

            if(event.wheel.y > 0){ // Mouse wheel go up
                _rayHexagon = std::min(_maxZoomRayHexagon,static_cast<int16_t>(_rayHexagon+_rayStep));
            }
        }
        else if(event.type == SDL_KEYDOWN){ 
            if(event.key.keysym.sym == SDLK_KP_MINUS){
                _rayHexagon = std::max(_minZoomRayHexagon,static_cast<int16_t>(_rayHexagon-_rayStep));
            }

            if(event.key.keysym.sym == SDLK_KP_PLUS){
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
    SDL_Quit();
}