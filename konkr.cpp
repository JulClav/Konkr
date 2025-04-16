#include "Game.hpp"
#include "globalInclude.hpp"
#include "MapLoader.hpp"

int main(){
    // MapLoader::load_map("./maps/exemple.txt");

    std::unique_ptr<Game> g = std::make_unique<Game>();
    g->run_game_loop();

    return 0;
}