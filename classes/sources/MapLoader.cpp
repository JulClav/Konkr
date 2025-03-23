#include "MapLoader.h"

// Define and initialize static constants
const std::string MapLoader::_cookie = "3?08d:%2@U0~%M[";

std::unique_ptr<std::ifstream> MapLoader::open_file(const std::string& path)
{
    auto map = std::make_unique<std::ifstream>(path);
    if (!map->is_open()) {
        // TODO afficher un msg comme quoi la map ne peut pas être ouverte
        throw FilePathException("couldn't open file : " + path );
    }
    return std::move(map);
}

const bool MapLoader::cookie_check(std::ifstream& map)
{
    std::string first_line;
    if(!std::getline(map,first_line)) { std::cerr << "empty file" << std::endl;}
    if(first_line == MapLoader::_cookie)
        return true;
    return false;
}


void MapLoader::init_infos(std::ifstream& map)
{
    std::string curr_line;
    try {
        // reading the first line : x size of the map
        curr_line = read_line(map);
        int x_sz = read_number(curr_line,MAP_SIZE_LOWER,MAP_SIZE_UPPER);

        // reading the second line : y size of the map
        curr_line = read_line(map);
        int y_sz = read_number(curr_line,MAP_SIZE_LOWER,MAP_SIZE_UPPER);

        // reading the thirs line : nb of players
        curr_line = read_line(map);
        int nb_players = read_number(curr_line,1,4);

        std::cout << "Map size " << x_sz << ":" << y_sz << " for " << nb_players << " players" << std::endl;
        // TODO replace print by initialization of whatever will be initialized
        
    } catch (const ReadNumberException& e) {
        throw InitInfosException(std::string("couldn't go through init infos : ") + e.what());
    } catch (const )
    
}

std::string MapLoader::read_line(std::ifstream& map)
{
    std::string line;
    if(!std::getline(map,line)) { 
        return line;
    }
    return line;
}

int MapLoader::read_number(std::string num,int lower_limit, int upper_limit)
{
    try {
        int ret = std::stoi(num);
        if(ret < lower_limit)
        {
            throw ReadNumberException(std::to_string(ret) + " is lesser than lower limit");
        } else if (ret > upper_limit) {
            throw ReadNumberException(std::to_string(ret) + " is greater than upper limit");
        }
        return ret;
    } catch (const std::invalid_argument& e) {
        throw ReadNumberException(num + " isn't a valid number");
    } catch (const std::out_of_range& e) {
        throw ReadNumberException(num + " is out of range, int range : -2 147 483 648 to 2 147 483 647");
    }
}

void MapLoader::load_map(const std::string& path)
{
    try {
        auto map = open_file(path);
        if(map == nullptr)
        {
            // TODO exit smoothly the mapLoading or give an error telling to do so
        }
        bool check = cookie_check(*map);
        if(!check)
        {
            std::cerr << "starting cookie not found, you either put the wrong starting cookie on the file or provided a non map file" << std::endl;
            return;
            // TODO exit smoothly the mapLoading or give an error telling to do so
        }
        std::cout << "the starting cookie is valid" << std::endl;
        init_infos(*map);

    } catch (const FilePathException& e) {
        // TODO handle file path exception
        std::cerr << e.what() << std::endl;
        return;
    } catch (const InitInfosException& e) {
        // TODO handle init info exception
        std::cerr << e.what() << std::endl;
        return;
    }
}
/** WIP
 * 

void load_tile(std::string& line)
{
    if (line.size() == 0)
        throw LoadTileException("the string is empty.");
    char tile=line[0];
    switch (tile) {
        case T_OCEAN:
            std::cout << "This is an Ocean tile.\n";
            //TODO set the tile
            line.erase(0,1);
            return;
        case T_FOREST:
            std::cout << "This is a Forest tile.\n";
            break;
        case T_NOOWN:
            std::cout << "This tile is unowned.\n";
            break;
        case T_P1:
            std::cout << "Owned by Player 1.\n";
            break;
        case T_P2:
            std::cout << "Owned by Player 2.\n";
            break;
        case T_P3:
            std::cout << "Owned by Player 3.\n";
            break;
        case T_P4:
            std::cout << "Owned by Player 4.\n";
            break;
        default:
            throw TileLoadException("not a registered tile type");
    }
}
*/