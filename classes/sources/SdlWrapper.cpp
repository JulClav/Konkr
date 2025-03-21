#include "SdlWrapper.h"

SdlWrapper::SdlWrapper(uint width, uint height){
    if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
        std::cout<<"error initializing SDL: "<<SDL_GetError()<<std::endl;
    }
    
    _window = nullptr;
    _screenWidth = width;
    _screenHeight = height;

    _colorsUtils = {
        {BLACK, {0,0,0}},
        {WHITE, {255,255,255}},
        {OCEAN, {51,125,160}}
    };

    return;
}

void SdlWrapper::init_window(){
    // Initialize attributs
    _window = SDL_CreateWindow("Konkr CPP - JxA", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, _screenWidth, _screenHeight, SDL_WINDOW_SHOWN);
    _renderer = SDL_CreateRenderer(_window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    return;
}

void SdlWrapper::draw_color(SDL_Renderer* renderer, std::vector<uint8_t> color, uint8_t alpha){
    SDL_SetRenderDrawColor(renderer,color[0],color[1],color[2],alpha);
}

void SdlWrapper::draw_terrain(){
    draw_color(_renderer,_colorsUtils[OCEAN],255);
    SDL_RenderClear(_renderer); // Efface l'écran avec la dernière couleur mise dans SDL_SetRenderDrawColor
}

void SdlWrapper::update_renderer(){
    SDL_RenderPresent(_renderer);
}

bool SdlWrapper::process_input(){
    SDL_Event event;
    while (SDL_PollEvent(&event)){
        switch (event.type){
            case SDL_QUIT:
                return false;
                break;
            default:
                break;
        }
    }

    return true;
}

void SdlWrapper::destroy_window(){
    SDL_DestroyRenderer(_renderer);
    SDL_DestroyWindow(_window);
    SDL_Quit();
}