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

    static std::shared_ptr<Tile> create_tile(char tile_code ,char unit_code, uint16_t coins, int8_t nb_players);
};



class FactoryException : public std::runtime_error {
    public:
        explicit FactoryException(const std::string& message)
            : std::runtime_error(message) {}
    };
#endif // TILEFACTORY_H