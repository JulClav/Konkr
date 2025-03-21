#include "Game.h"

Game::Game(){
    _sdlWrapper = new SdlWrapper(1024,728);
    _sdlWrapper->init_window();   
}

void Game::run_game_loop(){
    while(_gameLoop){
        _gameLoop = _sdlWrapper->process_input();

        _sdlWrapper->draw_terrain();

        _sdlWrapper->update_renderer();
    }


    // Free memory of SDL
    _sdlWrapper->destroy_window();
}