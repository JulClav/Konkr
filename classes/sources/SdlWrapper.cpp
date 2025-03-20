#include "SdlWrapper.h"

SdlWrapper::SdlWrapper(uint width, uint height){
    if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
        std::cout<<"error initializing SDL: "<<SDL_GetError()<<std::endl;
    }
    
    _window = nullptr;
    _screenWidth = width;
    _screenHeight = height;

    return;
}

void SdlWrapper::init_window(){
    // Initialize attributs
    _window = SDL_CreateWindow("Konkr", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, _screenWidth, _screenHeight, SDL_WINDOW_SHOWN);
    _wSurface = SDL_GetWindowSurface(_window);

    SDL_FillRect(_wSurface, NULL, SDL_MapRGB(_wSurface->format, 0x33, 0x7D, 0xA0));
    return;
}

void SdlWrapper::update_surface(){
    // Update the surface
    SDL_UpdateWindowSurface(_window);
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
    SDL_DestroyWindow(_window);
    SDL_Quit();
}