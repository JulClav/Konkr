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
        {MUD, {83,60,62}}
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


void SdlWrapper::draw_poly_vertices(std::vector<Vertex> vertices, std::vector<uint8_t> color, uint8_t alpha){
    std::vector<Sint16> vx;
    std::vector<Sint16> vy;

    std::for_each(vertices.begin(),vertices.end(),[&vx, &vy](Vertex p){
        //std::cout<<"(x,y) -> ("<<p.x<<","<<p.y<<")"<<std::endl;
        vx.push_back(p.x);
        vy.push_back(p.y);
    });

    filledPolygonRGBA(_renderer,vx.data(),vy.data(),vx.size(),color[0],color[1],color[2],alpha);
}


void SdlWrapper::construct_interpolation(Vertex p1, Vertex p2, std::vector<Vertex>& vertices){
    Vertex vectHalfP1P3 = {static_cast<Sint16>((p2.x-p1.x)*1/2),static_cast<Sint16>((p2.y-p1.y)*1/2)};
    Vertex pHalf = {static_cast<Sint16>(vectHalfP1P3.x + p1.x),static_cast<Sint16>(vectHalfP1P3.y + p1.y)}; // Center of the edge between p1 and p3
    
    Vertex vectOrtho = {static_cast<Sint16>(-vectHalfP1P3.y),vectHalfP1P3.x}; // Vect orthogonal of the 1/2 vector p1p3
    // Displacement of pHalf
    pHalf.x += vectOrtho.x * _radiusHalfCircle;
    pHalf.y += vectOrtho.y * _radiusHalfCircle;

    for(double t=0.f;t<=1.f;t+=0.2f){
        Vertex p12 = {static_cast<Sint16>((1-t)*p1.x + t*pHalf.x) , static_cast<Sint16>((1-t)*p1.y + t*pHalf.y)};
        Vertex p23 = {static_cast<Sint16>((1-t)*pHalf.x + t*p2.x) , static_cast<Sint16>((1-t)*pHalf.y + t*p2.y)};
        Vertex p123 = {static_cast<Sint16>((1-t)*p12.x + t*p23.x) , static_cast<Sint16>((1-t)*p12.y + t*p23.y)};
        vertices.push_back(p123);
    }
}


void SdlWrapper::draw_poly(Sint16 xCenter, Sint16 yCenter, std::vector<uint8_t> color, uint8_t alpha, std::vector<enumColor> neighbors, bool drawBackground){
    // Compute vertices of the hexagon
    Sint16 shrinkNb = (drawBackground?0:_rayHexagon*0.08);
    Sint16 adj = _rayHexagon * cos(M_PI/6) - shrinkNb;
    Sint16 opp = _rayHexagon * sin(M_PI/6) * sqrt(3)/2 - shrinkNb;
    Sint16 yRay = _rayHexagon*sqrt(3)/2 - shrinkNb;
    //Sint16 yRayFactor = factor * yRay;
    Sint16 yBackgroundOffset = (drawBackground)?yRay/_offsetFactorYBackground:0;

    yCenter +=yBackgroundOffset;

    std::vector<Vertex> verticesConstruct = { // Render from the one in the south of the hexagon, then anti-clockwise
        {              /*x*/ xCenter, /*y*/ static_cast<Sint16>(yCenter+yRay)},
        {static_cast<Sint16>(xCenter+adj) , static_cast<Sint16>(yCenter+opp)},
        {static_cast<Sint16>(xCenter+adj) , static_cast<Sint16>(yCenter-opp)}, //
        {                    xCenter      , static_cast<Sint16>(yCenter-yRay)}, //
        {static_cast<Sint16>(xCenter-adj) , static_cast<Sint16>(yCenter-opp)}, //
        {static_cast<Sint16>(xCenter-adj) , static_cast<Sint16>(yCenter+opp)}
    };

    if(neighbors.size() != verticesConstruct.size()){
        std::cerr << "SdlWrapper::draw_poly : The list of neighbors isn't equal to 6 but to "<< neighbors.size() << "." << std::endl;
        exit(1);
    }

    // Compute vertices for the half sphere shape on the edges of the hexagon (to make look it rounder)
    std::vector<Vertex> verticesHalfSphere;

    verticesHalfSphere.push_back(verticesConstruct[0]);
    
    int i=0;
    for(std::vector<Vertex>::iterator it = verticesConstruct.begin(); it!=verticesConstruct.end(); ++it,i++){
        Vertex p1 = *it; Vertex p2 = *(std::next(it) == verticesConstruct.end() ? verticesConstruct.begin() : std::next(it));
        
        //if(neighbors[i] == EMPTY)
            construct_interpolation(p1,p2,verticesHalfSphere);

        verticesHalfSphere.push_back(p2);
    } 
    
    // Draw the hexagon
    draw_poly_vertices(verticesHalfSphere,color,alpha);   
}


std::vector<enumColor> SdlWrapper::get_6_neighbors(std::vector<enumColor> terrain, int nbColGrid, int nbLinesGrid, int numCol, int numLines){
    std::vector<enumColor> neighbors; // Start the one at South East then anti clockwise
    neighbors.reserve(6);

    if(numLines%2 == 1){
        neighbors.push_back((numCol == nbColGrid-1 || numLines == nbLinesGrid-1)?EMPTY:(terrain[numCol+1 + (numLines+1)*nbColGrid]));
        neighbors.push_back((numCol == nbColGrid-1)?EMPTY:(terrain[numCol+1 + numLines*nbColGrid]));
        neighbors.push_back((numCol == nbColGrid-1 || numLines == 0)?EMPTY:(terrain[numCol+1 + (numLines-1)*nbColGrid]));
        neighbors.push_back((numLines == 0)?EMPTY:(terrain[numCol + (numLines-1)*nbColGrid]));
        neighbors.push_back((numCol == 0)?EMPTY:(terrain[numCol-1 + numLines*nbColGrid]));
        neighbors.push_back((numLines == nbLinesGrid-1)?EMPTY:(terrain[numCol + (numLines+1)*nbColGrid]));
    } else {
        neighbors.push_back((numLines == nbLinesGrid-1)?EMPTY:(terrain[numCol + (numLines+1)*nbColGrid]));
        neighbors.push_back((numCol == nbColGrid-1)?EMPTY:(terrain[numCol+1 + numLines*nbColGrid]));
        neighbors.push_back((numLines == 0)?EMPTY:(terrain[numCol + (numLines-1)*nbColGrid]));
        neighbors.push_back((numCol == 0 || numLines == 0)?EMPTY:(terrain[numCol-1 + (numLines-1)*nbColGrid]));
        neighbors.push_back((numCol == 0)?EMPTY:(terrain[numCol-1 + numLines*nbColGrid]));
        neighbors.push_back((numLines == nbLinesGrid-1 || numCol == 0)?EMPTY:(terrain[numCol-1 + (numLines+1)*nbColGrid]));
    }

    if(neighbors.size() != 6)
        std::cerr<< "SdlWrapper::get_6_neighbors : The number of neighbors isn't equal to 6" << std::endl;
    
    return neighbors;
}

void SdlWrapper::draw_ocean(){
    // Draw the ocean in the background
    SDL_SetRenderDrawColor(_renderer,_colorsUtils[EMPTY][0],_colorsUtils[EMPTY][1],_colorsUtils[EMPTY][2],255);
    SDL_RenderClear(_renderer);
}

void SdlWrapper::draw_terrain(std::vector<enumColor> terrain, int nbCol, int nbLines, bool drawBackground){
    Sint16 xDisplacement = _rayHexagon*cos(M_PI/6);
    Sint16 yTopVertex = (_rayHexagon*sqrt(3)/2);
    Sint16 ySideVertex = (_rayHexagon*sin(M_PI/6)*sqrt(3)/2);
    Sint16 yDisplacementHexa = yTopVertex + ySideVertex;

    Sint16 maxTerrainWidth = nbCol * (xDisplacement*2) + xDisplacement;
    Sint16 maxTerrainHeight = nbLines * yDisplacementHexa + (yTopVertex-ySideVertex);

    Vertex offsetCenterWindow = {static_cast<Sint16>((_screenWidth-maxTerrainWidth)/2),static_cast<Sint16>((_screenHeight-maxTerrainHeight)/2)};

    // Draw the terrain in argument
    int col = 0;
    int lines = 0;
    std::for_each(terrain.begin(),terrain.end(),
        [this, &col, &lines, nbLines, nbCol,xDisplacement,yTopVertex,yDisplacementHexa,offsetCenterWindow,terrain,drawBackground](enumColor t){
            if(t != EMPTY){
                Sint16 offset = 0;

                if(lines%2)
                    offset = xDisplacement;

                // Check 6-neighbors
                std::vector<enumColor> neighbors = get_6_neighbors(terrain, nbCol, nbLines, col, lines);
                
                // Computing color
                std::vector<uint8_t> color = (drawBackground)?_colorsUtils[MUD]:_colorsUtils[t];

                draw_poly(
                    xDisplacement*(1+2*col) + offset + offsetCenterWindow.x,
                    yTopVertex + yDisplacementHexa*lines + offsetCenterWindow.y,
                    color, 255,
                    neighbors,
                    drawBackground
                );
            }

            col++;
            if(col == nbCol){
                col = 0;
                lines +=1;
            }
        }
    );
}


void SdlWrapper::update_renderer(){
    SDL_RenderPresent(_renderer);
}


bool SdlWrapper::process_input(){
    SDL_Event event;
    while (SDL_PollEvent(&event)){
        if(event.type == SDL_QUIT){
            return false;
        }
        else if(event.type == SDL_MOUSEWHEEL){ 
            if(event.wheel.y < 0){ // Mouse wheel go down
                _rayHexagon = std::max(_minZoomRayHexagon,static_cast<Sint16>(_rayHexagon-_rayStep));
            }

            if(event.wheel.y > 0){ // Mouse wheel go up
                _rayHexagon = std::min(_maxZoomRayHexagon,static_cast<Sint16>(_rayHexagon+_rayStep));
            }
        }
        else if(event.type == SDL_KEYDOWN){ 
            if(event.key.keysym.sym == SDLK_KP_MINUS){
                _rayHexagon = std::max(_minZoomRayHexagon,static_cast<Sint16>(_rayHexagon-_rayStep));
            }

            if(event.key.keysym.sym == SDLK_KP_PLUS){
                _rayHexagon = std::min(_maxZoomRayHexagon,static_cast<Sint16>(_rayHexagon+_rayStep));
            }
        } 
    }

    return true;
}

void SdlWrapper::destroy_window(){
    SDL_DestroyRenderer(_renderer);
    SDL_DestroyWindow(_window);
    SDL_Quit();
}