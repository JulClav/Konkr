#ifndef MAP_LOADER_HPP
#define MAP_LOADER_HPP

/// @brief smallest size of a map
#define MAP_SIZE_LOWER 4
/// @brief highest size of amap
#define MAP_SIZE_UPPER 256
/// @brief max number of coins a town can start with
#define MAX_COINS 10000 

#define STARTING_LINE_GRID 5
#define MAP_COOKIE "3?08d:%2@U0~%M["

#include "globalInclude.hpp"
#include "Tile.hpp"
#include "Tiles.hpp"
#include "Units.hpp"
#include "TileFactory.hpp"
#include <fstream>
#include <string>
#include <stdexcept>

/// @brief IniInf is a tuple of map basic infos : width, height, nb of players
using IniInf = std::tuple<int, int, int>;
/// @brief ShrFile refer to shared pointer on a std::ifstream
using ShrFile = std::shared_ptr<std::ifstream>;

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


class MapLoader{
    private:


        /// @brief turn a char into string correspondign to TileEnum debug only
        /// @param tile a char correspondign to a TileEnum type
        /// @return a strong indicating tile nature
        static inline const char* TileEnumToString(char tile) {
            switch (tile) {
                case T_OCEAN:   return "Ocean";
                case T_FOREST:  return "Forest";
                case T_NOOWN:   return "No Owner";
                case T_P1:      return "Player 1";
                case T_P2:      return "Player 2";
                case T_P3:      return "Player 3";
                case T_P4:      return "Player 4";
                default:        return "Unknown Tile";
            }
        }



        /// @brief turn a char into string correspondign to TileEnum debug purpose only
        /// @param tile a char correspondign to a TileEnum type
        /// @return a strong indicating tile nature
        static inline const char* UnitEnumToString(char unit) {
            switch (unit) {
                case U_EMPTY:    return "Empty";
                case U_PEASANT:  return "Peasant";
                case U_PIKEMAN:  return "Pikeman";
                case U_KNIGHT:   return "Knight";
                case U_HERO:     return "Hero";
                case U_CITY:     return "City";
                case U_TOWER:    return "Tower";
                case U_BANDIT:   return "Bandit";
                default:         return "Unknown Unit";
            }
        }

        /// @brief open the file at path and return the stream to read it
        /// @param path path to a given file, should me a map file
        /// @throws FilePathException When failing to open the file indicated by path
        /// @return stream to read the file opened
        static ShrFile open_file(const std::string path);
        
        /// @brief check whether the filestream first line is the magic cookie or not
        /// @param map filestream containing infos to load a map
        /// @return true if the magic cookie is at the first line false in any other case
        const static bool cookie_check(ShrFile map);

        /// @brief read the initial infos of the map
        /// @param map filestream containing infos to load a map
        /// @throws InitInfosException when failed to read the infos of the map
        static IniInf init_infos(ShrFile map);

        /// @brief read a line from the filestream
        /// @param map filestream containing infos to load a map
        /// @return return the line read as a std::string
        static void read_line(ShrFile map,std::shared_ptr<std::string> line);

        /// @brief try to turn the String in a number
        /// @param num the string to convert
        /// @param lower_limit if num is under this value throw an exception
        /// @param upper_limit if num is above this value throw an exception
        /// @throws ReadNumberException when limits aren't respected or the numbr couldn't be read properly
        /// @return the number read as an int
        static int read_number(std::string num,int lower_limit, int upper_limit);

        /// @brief load the whole grid base on the map file
        /// @param map filestream read to load the map
        /// @param terrain vector of the Tiles on the map
        /// @param x_size x_size of the map
        /// @param y_size y_size of the map
        /// @param nb_players number of players for this map
        static shrTerrain load_grid(ShrFile map, int x_size, int y_size, int8_t nb_players);

        /// @brief Loads a tile from a line of tiles.
        /// 
        /// This function parses a line containing one or more tiles' information,
        /// reads and erases the characters, and then calls the Tile factory to build
        /// the corresponding Tile class.
        /// 
        /// @param line A Tiles data string from the map loading file
        /// @throws LoadTileException If the input string is empty or if expected characters are missing.
        /// @throws ReadNumberException If the coin value is not a valid integer or is out of range.
        /// 
        /// What the line string should look like:
        /// 
        /// - A character representing the tile nature, see @ref TileEnum.
        /// - If the first character isn't @ref TileEnum::T_OCEAN or @ref TileEnum::T_FOREST,
        ///   a character encoding the @ref UnitEnum should follow.
        /// - If this character is @ref UnitEnum::U_CITY, a string of digits ending with a 'g' character is expected.
        /// - Either \\n or another tile.
        static shrTile load_tile(std::shared_ptr<std::string> line, int8_t nb_players);
    
    public:
        MapLoader();

        ~MapLoader();
        /// @brief load a the map stocked in the file at path location
        /// @param path location of the file used to initialize the map
        /// @return a tuple containing the  pointer to map vector, a tuple of infos on the map (size, nb of players)
        static std::tuple<shrTerrain,IniInf> load_map(const std::string path);
    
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
    
class LoadGridException : public std::runtime_error {
    public:
        explicit LoadGridException(const std::string& message)
            : std::runtime_error(message) {}
    };

class LoadMapException : public std::runtime_error {
    public:
        explicit LoadMapException(const std::string& message)
            : std::runtime_error(message) {}
    };

#endif