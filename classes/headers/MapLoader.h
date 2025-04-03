#ifndef MAP_LOADER_H
#define MAP_LOADER_H

#define MAP_SIZE_LOWER 8
#define MAP_SIZE_UPPER 256

#include "globalInclude.h"
#include <fstream>
#include <string>
#include <stdexcept>




class MapLoader{
    private:
        static const std::string _cookie;
        static int _x_size;
        static int _y_size;
        static int nb_players;

        /// @enum TileEnum
        /// @brief represent all basic type of tiles
        enum TileEnum {
            T_OCEAN = 'o',
            T_FOREST = 'f',
            T_NOOWN = 'n',
            T_P1 = 'a',
            T_P2 = 'b',
            T_P3 = 'c',
            T_P4 = 'd'
        };

        /// @enum UnitEnum
        /// @brief represent units which can wander the tiles
        enum UnitEnum {
            U_EMPTY = 'E',
            U_PEASANT = 'F',
            U_PIKEMAN = 'P',
            U_KNIGHT = 'K',
            U_HERO = 'H',
            U_CITY = 'C',
            U_TOWER = 'T',
            U_BANDIT = 'B'
        };

        // void should be replaced with a Tiles reference
        static void read_tile();
        static std::unique_ptr<std::ifstream> open_file(const std::string& path);

        /// function that check if the file's current line is the cookie marking this game's maps
        ///  return true if the first line is the cookie and else otherwise
        ///
        const static bool cookie_check(std::unique_ptr<std::ifstream> map);

        // read the init infos of the map size and nb of player
        static void init_infos(std::unique_ptr<std::ifstream> map);

        // read a line from the map file and return it as std::string
        static std::string read_line(std::unique_ptr<std::ifstream> map);

        // turn the string to a number if the string is number like
        static int read_number(std::string num,int lower_limit, int upper_limit);

        // load all the tiles of the grid
        static void load_grid(std::unique_ptr<std::ifstream> map);

        /// @brief Loads a tile from a line.
        /// 
        /// This function parses a line containing one or more tiles' information,
        /// reads and erases the characters, and then calls the Tile factory to build
        /// the corresponding Tile class.
        /// 
        /// @param line A string representing the tile data.
        /// @throws LoadTileException If the input string is empty or if expected characters are missing.
        /// @throws ReadNumberException If the coin value is not a valid integer or is out of range.
        /// 
        /// What the line string should look like:
        /// 
        /// - A character representing the tile nature, see @ref TileEnum.
        /// - If the first character isn't @ref TileEnum::T_OCEAN or @ref TileEnum::T_FOREST,
        ///   a character encoding the @ref UnitEnum should follow.
        /// - If this character is @ref UnitEnum::U_CITY, a string of digits ending with a 'g' character is expected.
        /// - Either \n or another tile.
        static void load_tile(std::string line);
    
    public:


        /// @brief void should be replaced with the class instanciating the map
        static void load_map(const std::string path);
    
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