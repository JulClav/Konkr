#include "Game.h"
#include "globalInclude.h"
#include "MapLoader.h"

int main(){
    std::unique_ptr<Game> g = std::make_unique<Game>();
    g->run_game_loop();

    return 0;
}