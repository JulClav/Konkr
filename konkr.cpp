#include "Game.hpp"
#include "globalInclude.hpp"
#include "MapLoader.hpp"

int main(){
    // MapLoader::load_map("./maps/exemple.txt");

    int nbOfPlayer = 3;
    std::unique_ptr<Game> g = std::make_unique<Game>(nbOfPlayer);
    g->run_game_loop();

    return 0;
}