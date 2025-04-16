#include "MapLoader.hpp"
#include <stdexcept>


// Define and initialize static constants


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
    std::string first_line;
    std::getline(*map,first_line);
    if(first_line == MAP_COOKIE)
        return true;
    return false;
}


std::tuple<int, int, int> MapLoader::init_infos(std::shared_ptr<std::ifstream> map)
{
    auto curr_line = std::make_shared<std::string>();
    try {
        // reading the first line : x size of the map
        read_line(map,curr_line);
        int x_sz{read_number(*curr_line,MAP_SIZE_LOWER,MAP_SIZE_UPPER)};
        // reading the second line : y size of the map
        read_line(map,curr_line);
        int y_sz{read_number(*curr_line,MAP_SIZE_LOWER,MAP_SIZE_UPPER)};
        // reading the thirs line : nb of players
        read_line(map,curr_line);
        int nb_players{read_number(*curr_line,1,4)};
        #ifdef DEBUG
        std::cout << "Map size " << x_sz << ":" << y_sz << " for " << nb_players << " players" << std::endl;
        #endif
        std::tuple<int,int,int> ret(x_sz,y_sz,nb_players);
        return ret;
    } catch (const ReadNumberException& e) {
        throw InitInfosException(std::string("init infos failed due to an erroneous number\n\t") + e.what());
    } 
    
}

void MapLoader::read_line(std::shared_ptr<std::ifstream> map,std::shared_ptr<std::string> line)
{
    std::getline(*map,*line);
    // format the line to remove all spaces
    line->erase(std::remove_if(line->begin(), line->end(),
        [](unsigned char c) { return std::isspace(c); }),
        line->end());
}

int MapLoader::read_number(std::string num,int lower_limit, int upper_limit)
{
    try {
        size_t idx;
        int ret {std::stoi(num,&idx)};
        if(idx != num.size())
            throw ReadNumberException("Parasites characters from the character at index " + std::to_string(idx) + " should be removed from : " + num);
        if(ret < lower_limit)
        {
            throw ReadNumberException(std::to_string(ret) + " is lesser than lower limit (" + std::to_string(lower_limit) + ")");
        } else if (ret > upper_limit) {
            throw ReadNumberException(std::to_string(ret) + " is greater than upper limit (" + std::to_string(upper_limit) + ")");
        }
        return ret;
    } catch (const std::invalid_argument& e) {
        throw ReadNumberException(num + " isn't a valid number");
    } catch (const std::out_of_range& e) {
        throw ReadNumberException(num + " is out of range, int range : -2 147 483 648 to 2 147 483 647");
    }
}

uniTerrain MapLoader::load_map(const std::string path)
{
    try {
        
        auto map {open_file(path)};

        if(!cookie_check(map))
        {
            throw LoadMapException("Failed to load the map: The first line isn't the cookie, this file must not be a map");
            // TODO exit smoothly the mapLoading or give an error telling to do so
        }
        #ifdef DEBUG
        std::cout << "the starting cookie is valid" << std::endl;
        #endif

        std::tuple<int,int,int> infos {init_infos(map)};
        #ifdef DEBUG
        std::cout << "init infos is valid" << std::endl;
        #endif

        uniTerrain terrain = load_grid(map, std::get<0>(infos), std::get<1>(infos), std::get<2>(infos));
        #ifdef DEBUG
        std::cout << "grid is valid : " << std::endl;
        /// uncomment to print each elt of the vector
        // for (const auto& elt : *terrain)
        // {
        //     std::cout << *elt << std::endl;
        // }
        #endif
        
        
        return std::move(terrain);
    } catch (const FilePathException& e) {
        // TODO handle file path exception
        throw LoadMapException(std::string("Failed to load the map: ") + e.what());
    } catch (const InitInfosException& e) {
        // TODO handle init info exception
        throw LoadMapException(std::string("Failed to load the map: ") + e.what());
    } catch (const LoadGridException& e) {
        // TODO handle LoadGrid info exception
        throw LoadMapException(std::string("Failed to load the map: ") + e.what());
    }
}



shrTile MapLoader::load_tile(std::shared_ptr<std::string> line)
{
    try {

        auto sz{line->size()};
        int nb_r{0};
        if (sz == 0)
            throw LoadTileException("the string is empty.");
        
        char tile=(*line)[nb_r++];
        char unit{'E'};
        int  coins{-1};

        if (tile != T_OCEAN && tile != T_FOREST && sz >= 1) 
        {
            unit = (*line)[nb_r++];
        }

        std::string coins_str{""};
        if (unit == U_CITY) {

            while (nb_r < sz && std::isdigit(static_cast<unsigned char>((*line)[nb_r])))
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

        // call to the factory with all these paramters, the factory will build the Tile accordingly of return an exception if some parameters are wrong
        return TFactory::create_tile(tile,unit,coins);
    } catch (const ReadNumberException& e) {
        throw LoadTileException(e.what());
    } catch( const FactoryException& e) {
        throw LoadTileException(e.what());
    }
}

uniTerrain MapLoader::load_grid(std::shared_ptr<std::ifstream> map, int x_size, int y_size, int nb_players)
{
    uniTerrain terrain = std::make_unique<vecShrTile>();
    terrain->resize((x_size+2)*(y_size+2));
    short y,x;
    auto curr_line = std::make_shared<std::string>();
    try{
        // TODO must fill the outer border with ocean:
        
        for(y = 0 ; y < y_size+2 ; y++)
        {
            if(y!= 0 && y != y_size+1)
                read_line(map,curr_line);

            for(x = 0 ; x < x_size+2 ; x++)
            {
                if(y == 0 || y == y_size+1 || x == 0 || x == x_size+1) {
                    (*terrain)[y*(x_size+2)+x] = std::make_shared<TileScenery>(0);
                } else {
                    (*terrain)[y*(x_size+2)+x] = load_tile(curr_line);
                }
                
                // TODO resolve so this isn't necessary anymore
                (*terrain)[y*(x_size+2)+x]->set_index_grid({x,y});
                (*terrain)[y*(x_size+2)+x]->set_num_grid(x_size+2,y_size+2);
                
            }
            if( !curr_line->empty())
                throw LoadGridException(std::string("Line: ") + std::to_string(y+STARTING_LINE_GRID-1) + std::string(" got more characters than it should : " + *curr_line));
        }
        return std::move(terrain);
    }catch (const LoadTileException& e) {
        std::string err_msg = "error on tile [" + std::to_string(y) + "," + std::to_string(x) + "] " + e.what();
        throw LoadGridException(err_msg);
    }
}
