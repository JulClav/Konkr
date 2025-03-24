#include "Game.h"

Game::Game(){
    _sdlWrapper = new SdlWrapper(1024,728);
    _sdlWrapper->init_window();   
}

std::vector<enumColor> Game::get_terrain(){
    std::vector<enumColor> v = {
        PLAYER_NO_CONNECTED, PLAYER_NO_CONNECTED, PLAYER_CONNECTED, PLAYER_CONNECTED, PLAYER_CONNECTED,
        PLAYER_NO_CONNECTED, EMPTY, EMPTY, PLAYER_CONNECTED, PLAYER_CONNECTED,
        PLAYER_CONNECTED, PLAYER_CONNECTED, EMPTY, PLAYER_CONNECTED, PLAYER_CONNECTED,
        EMPTY, PLAYER_CONNECTED, PLAYER_CONNECTED, PLAYER_CONNECTED, PLAYER_CONNECTED
    };

    return v;
}

void Game::run_game_loop(){
    
    while(_gameLoop){
        _gameLoop = _sdlWrapper->process_input();

        std::vector<enumColor> terrain = get_terrain();
        _sdlWrapper->draw_ocean();

        _sdlWrapper->draw_terrain(terrain,5,4,true);
        _sdlWrapper->draw_terrain(terrain,5,4,false);

        _sdlWrapper->update_renderer();
    }
}