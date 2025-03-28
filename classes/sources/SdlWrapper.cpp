#include "SdlWrapper.h"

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


void SdlWrapper::draw_poly_vertices(std::vector<Point<int16_t>> vertices, std::vector<uint8_t> color, uint8_t alpha){
    std::vector<int16_t> vx;
    std::vector<int16_t> vy;

    std::for_each(vertices.begin(),vertices.end(),[&vx, &vy](Point<int16_t> p){
        //std::cout<<"(x,y) -> ("<<p.x<<","<<p.y<<")"<<std::endl;
        vx.push_back(p.x);
        vy.push_back(p.y);
    });

    filledPolygonRGBA(_renderer,vx.data(),vy.data(),vx.size(),color[0],color[1],color[2],alpha);
}


void SdlWrapper::construct_interpolation(Point<int16_t> p1, Point<int16_t> p2, std::vector<Point<int16_t>>& vertices, float factorVect){
    Point<int16_t> vectHalfP1P3 = {static_cast<int16_t>((p2.x-p1.x)*factorVect),static_cast<int16_t>((p2.y-p1.y)*factorVect)};
    Point<int16_t> pHalf = {static_cast<int16_t>(vectHalfP1P3.x + p1.x),static_cast<int16_t>(vectHalfP1P3.y + p1.y)}; // Center of the edge between p1 and p3
    
    Point<int16_t> vectOrtho = {static_cast<int16_t>(-vectHalfP1P3.y),vectHalfP1P3.x}; // Vect orthogonal of the factorVect*vector p1p3
    // Displacement of pHalf
    pHalf.x += vectOrtho.x * _radiusHalfCircle;
    pHalf.y += vectOrtho.y * _radiusHalfCircle;

    for(double t=0.f;t<=1.f;t+=0.2f){
        Point<int16_t> p12 = {static_cast<int16_t>((1-t)*p1.x + t*pHalf.x) , static_cast<int16_t>((1-t)*p1.y + t*pHalf.y)};
        Point<int16_t> p23 = {static_cast<int16_t>((1-t)*pHalf.x + t*p2.x) , static_cast<int16_t>((1-t)*pHalf.y + t*p2.y)};
        Point<int16_t> p123 = {static_cast<int16_t>((1-t)*p12.x + t*p23.x) , static_cast<int16_t>((1-t)*p12.y + t*p23.y)};
        vertices.push_back(p123);
    }
}


void SdlWrapper::draw_poly(int16_t xCenter, int16_t yCenter, ColorEnum color, uint8_t alpha, std::vector<Tile> neighbours, bool drawBackground){
    // Compute vertices of the hexagon
    int16_t shrinkNb = _rayHexagon*0.1f;
    int16_t adj = _rayHexagon * cos(M_PI/6) - shrinkNb;
    int16_t opp = _rayHexagon * sin(M_PI/6) * sqrt(3)/2.f - shrinkNb;
    int16_t yRay = _rayHexagon*sqrt(3)/2.f - shrinkNb;

    int16_t yBackgroundOffset = (drawBackground)?yRay/5.f:0;
    yCenter +=yBackgroundOffset;

    std::vector<Point<int16_t>> verticesConstruct = { // Render from the one in the south of the hexagon, then anti-clockwise
        {               /*x*/ xCenter, /*y*/ static_cast<int16_t>(yCenter+yRay)},
        {static_cast<int16_t>(xCenter+adj) , static_cast<int16_t>(yCenter+opp)},
        {static_cast<int16_t>(xCenter+adj) , static_cast<int16_t>(yCenter-opp)},
        {                     xCenter      , static_cast<int16_t>(yCenter-yRay)},
        {static_cast<int16_t>(xCenter-adj) , static_cast<int16_t>(yCenter-opp)},
        {static_cast<int16_t>(xCenter-adj) , static_cast<int16_t>(yCenter+opp)}
    };

    if(neighbours.size() != verticesConstruct.size()){
        std::cerr << "SdlWrapper::draw_poly : The list of neighbours isn't equal to 6 but to "<< neighbours.size() << "." << std::endl;
        exit(1);
    }

    // Compute vertices for the half sphere shape on the edges of the hexagon (to make look it rounder)
    std::vector<Point<int16_t>> verticesHalfSphere;

    verticesHalfSphere.push_back(verticesConstruct[0]);
    
    int i=0;
    for(std::vector<Point<int16_t>>::iterator it = verticesConstruct.begin(); it!=verticesConstruct.end(); ++it,i++){
        Point<int16_t> p1 = *it; Point<int16_t> p2 = *(std::next(it) == verticesConstruct.end() ? verticesConstruct.begin() : std::next(it));

        Point<int16_t> centroidNeighbourI = neighbours[i].get_centroid();
        ColorEnum typeNeighbourI = neighbours[i].get_color();
        Point<int16_t> centroidNeighbourI_p1 = neighbours[(i+1)%6].get_centroid();
        ColorEnum typeNeighbourI_p1 = neighbours[(i+1)%6].get_color();
        
        // Interpolation to make borders more round
        if(typeNeighbourI == EMPTY || (typeNeighbourI != color && !drawBackground))
                construct_interpolation(p1,p2,verticesHalfSphere,/*(i==1 || i==4)?0.5f:((i==0 || i==3)?0.33f:0.66f)*/0.5f);

        // Add points to the hexagon to fill space between same neighbours
        if(typeNeighbourI == color || (typeNeighbourI != EMPTY && drawBackground)){
            // Compute vector for point to the centroid
            int16_t vectCentroidNeighbourX = centroidNeighbourI.x - p1.x;
            int16_t vectCentroidNeighbourY = centroidNeighbourI.y - p1.y;
            Point<int16_t> p;
            float connectingFactor = 0.f; //0.25f
            p.x = p1.x + connectingFactor*vectCentroidNeighbourX;
            p.y = p1.y + connectingFactor*vectCentroidNeighbourY;

            verticesHalfSphere.push_back(p);

            vectCentroidNeighbourX = centroidNeighbourI.x - p2.x;
            vectCentroidNeighbourY = centroidNeighbourI.y - p2.y;
            p.x = p2.x + connectingFactor*vectCentroidNeighbourX;
            p.y = p2.y + connectingFactor*vectCentroidNeighbourY;

            if(typeNeighbourI_p1 == color || (typeNeighbourI_p1 != EMPTY && drawBackground)){
                vectCentroidNeighbourX = centroidNeighbourI_p1.x - p.x;
                vectCentroidNeighbourY = centroidNeighbourI_p1.y - p.y;
                p.x = p.x + connectingFactor*vectCentroidNeighbourX;
                p.y = p.y + connectingFactor*vectCentroidNeighbourY;
            }

            verticesHalfSphere.push_back(p);
        }

        verticesHalfSphere.push_back(p2);
    } 
    
    // Draw the hexagon
    draw_poly_vertices(verticesHalfSphere,_colorsUtils[color],alpha);   
}


std::vector<Tile> SdlWrapper::get_6_neighbours(std::vector<Tile> terrain, int nbColGrid, int nbLinesGrid, int numCol, int numLines){
    std::vector<Tile> neighbours; // Start the one at South East then anti clockwise
    neighbours.reserve(6);
    Tile emptyTile = Tile({0,0},EMPTY,-1);

    if(numLines%2 == 1){
        neighbours.push_back((numCol == nbColGrid-1 || numLines == nbLinesGrid-1)?emptyTile:(terrain[numCol+1 + (numLines+1)*nbColGrid]));
        neighbours.push_back((numCol == nbColGrid-1)?emptyTile:(terrain[numCol+1 + numLines*nbColGrid]));
        neighbours.push_back((numCol == nbColGrid-1 || numLines == 0)?emptyTile:(terrain[numCol+1 + (numLines-1)*nbColGrid]));
        neighbours.push_back((numLines == 0)?emptyTile:(terrain[numCol + (numLines-1)*nbColGrid]));
        neighbours.push_back((numCol == 0)?emptyTile:(terrain[numCol-1 + numLines*nbColGrid]));
        neighbours.push_back((numLines == nbLinesGrid-1)?emptyTile:(terrain[numCol + (numLines+1)*nbColGrid]));
    } else {
        neighbours.push_back((numLines == nbLinesGrid-1)?emptyTile:(terrain[numCol + (numLines+1)*nbColGrid]));
        neighbours.push_back((numCol == nbColGrid-1)?emptyTile:(terrain[numCol+1 + numLines*nbColGrid]));
        neighbours.push_back((numLines == 0)?emptyTile:(terrain[numCol + (numLines-1)*nbColGrid]));
        neighbours.push_back((numCol == 0 || numLines == 0)?emptyTile:(terrain[numCol-1 + (numLines-1)*nbColGrid]));
        neighbours.push_back((numCol == 0)?emptyTile:(terrain[numCol-1 + numLines*nbColGrid]));
        neighbours.push_back((numLines == nbLinesGrid-1 || numCol == 0)?emptyTile:(terrain[numCol-1 + (numLines+1)*nbColGrid]));
    }

    if(neighbours.size() != 6)
        std::cerr<< "SdlWrapper::get_6_neighbours : The number of neighbours isn't equal to 6" << std::endl;
    
    return neighbours;
}

void SdlWrapper::draw_ocean(){
    // Draw the ocean in the background
    SDL_SetRenderDrawColor(_renderer,_colorsUtils[EMPTY][0],_colorsUtils[EMPTY][1],_colorsUtils[EMPTY][2],255);
    SDL_RenderClear(_renderer);
}


void SdlWrapper::draw_terrain(std::vector<Tile> terrain, int nbCol, int nbLines, bool drawBackground, int index){
    // Draw the terrain in argument
    int ite = -1;
    std::for_each(terrain.begin(),terrain.end(),
        [this, nbLines, nbCol, terrain, drawBackground, &ite, index](Tile t){
            ++ite;
            if(t.get_color() != EMPTY){
                // Check 6-neighbours
                std::vector<Tile> neighbours = get_6_neighbours(terrain, nbCol, nbLines, t.get_num_col(), t.get_num_lines());
                
                Point<int16_t> centroid = t.get_centroid();
                ColorEnum color = (drawBackground)?MUD:t.get_color();
                if(index != -1 && ite == index)
                    color = HIGHLIGHT; 

                draw_poly(
                    centroid.x,
                    centroid.y,
                    color, 255,
                    neighbours,
                    drawBackground
                );
            }
        }
    );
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