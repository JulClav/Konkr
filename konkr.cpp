#include "Game.h"
#include "globalInclude.h"
#include "MapLoader.h"

int main(){
    Game g;
    std::string path;
    path = "./maps/exemple.txt";
    MapLoader::load_map(path);
    g.run_game_loop();

    return 0;
}