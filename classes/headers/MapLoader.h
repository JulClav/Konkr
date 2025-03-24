#ifndef MAP_LOADER_H
#define MAP_LOADER_H

#define MAP_SIZE_LOWER 8
#define MAP_SIZE_UPPER 256

#include "globalInclude.h"
#include <fstream>
#include <string>
#include <stdexcept>

enum TileEnum {
    T_OCEAN = 'o',
    T_FOREST = 'f',
    T_NOOWN = 'n',
    T_P1 = 'a',
    T_P2 = 'b',
    T_P3 = 'c',
    T_P4 = 'd'
};

enum Unit {
    U_EMPTY = 'E',
    U_PEASANT = 'F',
    U_PIKEMAN = 'P',
    U_KNIGHT = 'K',
    U_HERO = 'H',
    U_CITY = 'C',
    U_TOWER = 'T',
    U_BANDIT = 'B'
};



class MapLoader{
    private:
        static const std::string _cookie;
        static int _x_size;
        static int _y_size;
        static int nb_players;

        // void should be replaced with a Tiles reference
        static void read_tile();
        static std::unique_ptr<std::ifstream> open_file(const std::string& path);

        /** function that check if the file's current line is the cookie marking this game's maps
         *  return true if the first line is the cookie and else otherwise
         */ 
        const static bool cookie_check(std::ifstream& map);

        // read the init infos of the map size and nb of player
        static void init_infos(std::ifstream& map);

        // read a line from the map file and return it as std::string
        static std::string read_line(std::ifstream& map);

        // turn the string to a number if the string is number like
        static int read_number(std::string num,int lower_limit, int upper_limit);

        // load all the tiles of the grid
        static void load_grid(std::ifstream& map);

        // read a string to read a single tile and then remove all chars defining this tile
        static void load_tile(std::string& line);
    
    public:

    // void should be replaced with a the class instanciating the map
    static void load_map(const std::string& path);
    
};

class InitInfosException : public std::runtime_error {
    public:
        explicit InitInfosException(const std::string& message)
            : std::runtime_error(message) {}
    };
    
class ReadNumberException : public std::runtime_error {
    public:
        explicit ReadNumberException(const std::string& message)
            : std::runtime_error(message) {}
    };

class FilePathException : public std::runtime_error {
    public:
        explicit FilePathException(const std::string& message)
            : std::runtime_error(message) {}
    };

class LoadTileException : public std::runtime_error {
    public:
        explicit LoadTileException(const std::string& message)
            : std::runtime_error(message) {}
    };
    

#endif