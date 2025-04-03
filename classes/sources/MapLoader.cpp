#include "MapLoader.h"

// Define and initialize static constants
const std::string MapLoader::_cookie{"3?08d:%2@U0~%M["};

std::unique_ptr<std::ifstream> MapLoader::open_file(const std::string& path)
{
    auto map = std::make_unique<std::ifstream>(path);
    if (!map->is_open()) {
        // TODO afficher un msg comme quoi la map ne peut pas être ouverte
        throw FilePathException("couldn't open file : " + path );
    }
    return std::move(map);
}

const bool MapLoader::cookie_check(std::unique_ptr<std::ifstream> map)
{
    std::string first_line;
    if(!std::getline(*map,first_line)) { std::cerr << "empty file" << std::endl;}
    if(first_line == MapLoader::_cookie)
        return true;
    return false;
}


void MapLoader::init_infos(std::unique_ptr<std::ifstream> map)
{
    std::string curr_line;
    try {
        // reading the first line : x size of the map
        curr_line = read_line(std::move(map));
        int x_sz = read_number(curr_line,MAP_SIZE_LOWER,MAP_SIZE_UPPER);

        // reading the second line : y size of the map
        curr_line = read_line(std::move(map));
        int y_sz = read_number(curr_line,MAP_SIZE_LOWER,MAP_SIZE_UPPER);

        // reading the thirs line : nb of players
        curr_line = read_line(std::move(map));
        int nb_players = read_number(curr_line,1,4);

        std::cout << "Map size " << x_sz << ":" << y_sz << " for " << nb_players << " players" << std::endl;
        // TODO replace print by initialization of whatever will be initialized
        
    } catch (const ReadNumberException& e) {
        throw InitInfosException(std::string("couldn't go through init infos : ") + e.what());
    } 
    
}

std::string MapLoader::read_line(std::unique_ptr<std::ifstream> map)
{
    std::string line;
    if(!std::getline(*map,line)) { 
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

void MapLoader::load_map(const std::string path)
{
    try {
        auto map = open_file(path);
        if(map == nullptr)
        {
            // TODO exit smoothly the mapLoading or give an error telling to do so
        }
        bool check = cookie_check(std::move(map));
        if(!check)
        {
            std::cerr << "starting cookie not found, you either put the wrong starting cookie on the file or provided a non map file" << std::endl;
            return;
            // TODO exit smoothly the mapLoading or give an error telling to do so
        }
        std::cout << "the starting cookie is valid" << std::endl;
        init_infos(std::move(map));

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



void MapLoader::load_tile(std::string line)
{
    int sz = line.size();
    int nb_r = 0;
    if (sz == 0)
        throw LoadTileException("the string is empty.");
    
    char tile=line[nb_r++];
    char unit = ' ';
    int  coins = -1;
    if (tile != T_OCEAN && tile != T_FOREST && sz >= 1) 
    {
        unit = line[nb_r++];
    }
    std::string coins_str = "";
    if (unit == U_CITY)
    {
        while(sz < nb_r && isdigit(line[nb_r]))
        {
            coins_str += line[nb_r++];
        }
        // sz == nb_r -> this is the last tile of the line and the 'g' is missing
        // line[nb_r] != 'g' -> g missing after the coins digit
        if(sz == nb_r || line[nb_r] != 'g');
            throw LoadTileException("missing the \"g\" at the end of the coins number");

        try {
            coins = std::stoi(coins_str);
        } catch (const std::invalid_argument& e) {
            throw ReadNumberException(coins_str + " isn't a valid number");
        } catch (const std::out_of_range& e) {
            throw ReadNumberException(coins_str + " is out of range, int range : -2 147 483 648 to 2 147 483 647");
        }
    }
    
    line.erase(0,nb_r);
    // call to the factory with all these paramters, the factory will build the Tile accordingly of return an exception if some parameters are wrong
}


    


/*** TOKEEP FOR LATER USE
 *     switch (tile) {
        case T_OCEAN:
            std::cout << "Ocean";
            //TODO set the tile
            line.erase(0,1);
            return;
        case T_FOREST:
            std::cout << "Forest";
            //TODO set the tile
            line.erase(0,1);
            return;
            break;
        case T_NOOWN:
            std::cout << "Bandit territory ";
            break;
        case T_P1:
            std::cout << "P1 ";
            break;
        case T_P2:
            std::cout << "P2 ";
            break;
        case T_P3:
            std::cout << "P3 ";
            break;
        case T_P4:
            std::cout << "P4 ";
            break;
        default:
            throw LoadTileException("not a registered tile type");
    }







        switch (unit) {
        case U_EMPTY:
            std::cout << "Tile" << std::endl;
            
            line.erase(0,2);
            return;
        case U_PEASANT:
            std::cout << "Peasant" << std::endl;
            //TODO set the tile
            line.erase(0,2);
            return;
        case U_PIKEMAN:
            std::cout << "Pikeman" << std::endl;
            //TODO set the tile
            line.erase(0,2);
            return;
        case U_KNIGHT:
            std::cout << "Knight" << std::endl;
            //TODO set the tile
            line.erase(0,2);
            return;
        case U_HERO:
            std::cout << "Hero" << std::endl;
            //TODO set the tile
            line.erase(0,2);
            return;
        case U_CITY:
            std::cout << "City" << std::endl;
            break;
        case U_TOWER:
            std::cout << "Tower" << std::endl;
            return;
        case U_BANDIT:
            std::cout << "Bandit" << std::endl;
            return;
        default:
            throw LoadTileException("no unit corresponding to this char");
    }
 */