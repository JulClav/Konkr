#include "MapLoader.h"
#include <stdexcept>

// Define and initialize static constants
const std::string MapLoader::_cookie{"3?08d:%2@U0~%M["};

std::shared_ptr<std::ifstream> MapLoader::open_file(const std::string path)
{
    auto map = std::make_shared<std::ifstream>(path);
    if (!map->is_open()) {
        // TODO afficher un msg comme quoi la map ne peut pas être ouverte
        throw FilePathException("couldn't open file : " + path );
    }
    return std::move(map);
}

const bool MapLoader::cookie_check(std::shared_ptr<std::ifstream> map)
{
    if (!map || !map->is_open()) {
        throw InitInfosException("Map file stream is not open or is null.");
    }
    std::string first_line;
    std::getline(*map,first_line);
    if(first_line == MapLoader::_cookie)
        return true;
    return false;
}


std::tuple<int, int, int> MapLoader::init_infos(std::shared_ptr<std::ifstream> map)
{
    if (!map || !map->is_open()) {
        throw InitInfosException("Map file stream is not open or is null.");
    }
    auto curr_line = std::make_shared<std::string>();
    try {
        // reading the first line : x size of the map
        read_line(map,curr_line);
        int x_sz = read_number(*curr_line,MAP_SIZE_LOWER,MAP_SIZE_UPPER);
        // reading the second line : y size of the map
        read_line(map,curr_line);
        int y_sz = read_number(*curr_line,MAP_SIZE_LOWER,MAP_SIZE_UPPER);
        // reading the thirs line : nb of players
        read_line(map,curr_line);
        int nb_players = read_number(*curr_line,1,4);
        // TOREMOVE TEST
        // std::cout << "Map size " << x_sz << ":" << y_sz << " for " << nb_players << " players" << std::endl;
        // TODO replace print by initialization of whatever will be initialized
        std::tuple<int,int,int> ret(x_sz,y_sz,nb_players);
        return ret;
    } catch (const ReadNumberException& e) {
        throw InitInfosException(std::string("couldn't go through init infos : ") + e.what());
    } 
    
}

void MapLoader::read_line(std::shared_ptr<std::ifstream> map,std::shared_ptr<std::string> line)
{
    std::getline(*map,*line);
    line->erase(std::remove_if(line->begin(), line->end(),
        [](unsigned char c) { return std::isspace(c); }),
        line->end());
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

void MapLoader::load_map(const std::string path, std::vector<std::shared_ptr<Tile>> terrain)
{
    try {
        auto map = open_file(path);
        if(map == nullptr)
        {
            // TODO exit smoothly the mapLoading or give an error telling to do so
        }
        bool check = cookie_check(map);
        if(!check)
        {
            std::cerr << "starting cookie not found, you either put the wrong starting cookie on the file or provided a non map file" << std::endl;
            return;
            // TODO exit smoothly the mapLoading or give an error telling to do so
        }
        // std::cout << "the starting cookie is valid" << std::endl;
        std::tuple<int,int,int> infos = init_infos(map);
        // std::cout << "init infos is valid" << std::endl;
        load_grid(map, terrain, std::get<0>(infos), std::get<1>(infos), std::get<2>(infos));
        // std::cout << "grid is valid" << std::endl;
    } catch (const FilePathException& e) {
        // TODO handle file path exception
        std::cerr << e.what() << std::endl;
        return;
    } catch (const InitInfosException& e) {
        // TODO handle init info exception
        std::cerr << e.what() << std::endl;
        return;
    } catch (const LoadGridException& e) {
        // TODO handle LoadGrid info exception
        std::cerr << e.what() << std::endl;
        return;
    }
}



std::shared_ptr<Tile> MapLoader::load_tile(std::shared_ptr<std::string> line)
{
    try {
        int sz = line->size();
        int nb_r = 0;
        if (sz == 0)
            throw LoadTileException("the string is empty.");
        
        char tile=(*line)[nb_r++];
        char unit = ' ';
        int  coins = -1;
        if (tile != T_OCEAN && tile != T_FOREST && sz >= 1) 
        {
            unit = (*line)[nb_r++];
        }
        std::string coins_str = "";
        if (unit == U_CITY)
        {
            while(nb_r < sz && isdigit((*line)[nb_r]))
            {
                coins_str += (*line)[nb_r++];
            }
            // sz == nb_r -> this is the last tile of the line and the 'g' is missing
            // line[nb_r] != 'G' -> G missing after the coins digit
            if(sz == nb_r || (*line)[nb_r] != 'G')
                throw LoadTileException("missing the \"G\" at the end of the coins number");

            // we count the 'g' as read
            nb_r++;
                coins = read_number(coins_str,0,MAX_COINS);
            
        }
        
        line->erase(0,nb_r);
        // TOREMOVE TEST PURPOSE
        // std::cout << TileEnumToString(tile) << ":" << UnitEnumToString(unit) << ":" << coins << ";" <<std::endl;
        // call to the factory with all these paramters, the factory will build the Tile accordingly of return an exception if some parameters are wrong
        return nullptr ;// TileFactory(param) not yet implemented
    } catch (const ReadNumberException& e) {
        throw LoadTileException(std::string("couldn't load Tile : ") + e.what());
    } 
}

void MapLoader::load_grid(std::shared_ptr<std::ifstream> map, std::vector<std::shared_ptr<Tile>> terrain, int x_size, int y_size, int nb_players)
{
    terrain.reserve((x_size+2)*(y_size+2));
    try{
        for(int y = 1 ; y < y_size+1 ; y++)
        {
            auto curr_line = std::make_shared<std::string>();
            read_line(map,curr_line);
            for(int x = 1 ; x < x_size+1 ; x++)
            {
                // TOREMOVE TEST PURPOSE
                // std::cout << "[" << y << "," << x << "]" << " : ";
                terrain[y*(x_size+2)+x] = load_tile(curr_line);
            }
            if( !curr_line->empty())
                throw LoadGridException(std::string("Couldn't load grid : Line:" ) + std::to_string(y) + std::string(" got more information than it should : " + *curr_line));

        }
    }catch (const LoadTileException& e) {
        throw LoadGridException(std::string("couldn't load Grid : ") + e.what());
    }
}

void err_blank(std::shared_ptr<std::string> line)
{
    int sz = line->size();
    int indx = 0;
    while(indx < sz && isblank((*line)[indx])) {indx++;}
    line->erase(0,indx);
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