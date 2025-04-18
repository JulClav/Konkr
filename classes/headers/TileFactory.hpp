#ifndef TILEFACTORY_H
#define TILEFACTORY_H

#include "Units.hpp"
#include "Tiles.hpp"
#include "MapLoader.hpp"
#include <memory>
#include <stdexcept>

/// @brief Factory to create a Tile
/// @param tile char encoding tile type
/// @param unit char econding unit on tile
/// @param coins int encoding number of gold in city or camp units
/// @return Tile shared pointer

class TFactory {
    public: 
    TFactory() = default;
    ~TFactory() = default;

    /// @brief Create and inita Tile based on given infos 
    /// @param tile_code argument encoding which type should the Tile be
    /// @param unit_code argument encoding which type should the Unit on the Tile be
    /// @param coins argument encoding how much gold a gold stocking unit should have
    /// @param nb_players argument passing the number of players on the map to ensure the map has no Tile belonging to players above the limit
    /// @return a Tile shared pointer containing initialized Tile
    static std::shared_ptr<Tile> create_tile(char tile_code ,char unit_code, uint16_t coins, int8_t nb_players);

    /// @brief set the position of the tile in the grid
    /// @param tile tile whose position will be set
    /// @param x column in which the tile stand
    /// @param y line in which the tile stand
    /// @param numCol Column size of the grid
    /// @param numLines Line size of the grid
    static void set_tile_pos(shrTile tile, short x, short y, int numCol, int numLines);

    static bool upgrade_subject(shrUnit unit);
};



class FactoryException : public std::runtime_error {
    public:
        explicit FactoryException(const std::string& message)
            : std::runtime_error(message) {}
    };
#endif // TILEFACTORY_H