#include "SdlWrapper.h"

SdlWrapper::SdlWrapper(uint width, uint height){
    if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
        std::cout<<"error initializing SDL: "<<SDL_GetError()<<std::endl;
    }
    
    this->_window = nullptr;
    _screenWidth = width;
    _screenHeight = height;

    return;
}

void SdlWrapper::init_window(){
    this->_window = SDL_CreateWindow("Konkr", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, _screenWidth, _screenHeight, SDL_WINDOW_SHOWN);
    return;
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