#include "Game.h"

Game::Game(){
    _sdlWrapper = new SdlWrapper(1024,728);
    _sdlWrapper->init_window();   
}

void Game::run_game_loop(){
    while(_gameLoop){
        _gameLoop = _sdlWrapper->process_input();

        _sdlWrapper->update_surface();
    }


    // The game must shut down
    _sdlWrapper->destroy_window();
}