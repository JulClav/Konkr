#include "TileFactory.hpp"

std::shared_ptr<Tile> TFactory::create_tile(char tile_code, char unit_code, uint16_t coins,int8_t nb_players) {

    if(tile_code == TileEnum::T_NOOWN && (unit_code != UnitEnum::U_BANDIT && unit_code != UnitEnum::U_CITY && unit_code != UnitEnum::U_EMPTY))
    {
        std::string err = "can't have anything else than bandit and banditCamp on not owned lands. especially :" + unit_code;
        throw FactoryException(err );
    
    }
        
    std::shared_ptr<Tile> tile;
    std::shared_ptr<Unit> unit = nullptr;

    // Create the Unit (if any)
    switch (unit_code) {
        case UnitEnum::U_EMPTY:
            unit = nullptr;
            break; // No unit
        case UnitEnum::U_PEASANT:
            unit = std::make_shared<UnitSubjects>(1, 2);
            break;
        case UnitEnum::U_PIKEMAN:
            unit = std::make_shared<UnitSubjects>(2, 6);
            break;
        case UnitEnum::U_KNIGHT:
            unit = std::make_shared<UnitSubjects>(3, 18);
            break;
        case UnitEnum::U_HERO:
            unit = std::make_shared<UnitSubjects>(4, 54);
            break;
        case UnitEnum::U_BANDIT:
            unit = std::make_shared<UnitBandit>();
            break;
        case UnitEnum::U_CITY:
            if (tile_code == TileEnum::T_NOOWN) {
                unit = std::make_shared<UnitCamp>(coins);
            } else {
                unit = std::make_shared<UnitCity>(coins);
            }
            break;
        case UnitEnum::U_TOWER:
            unit = std::make_shared<UnitTower>();
            break;
        default:
            throw FactoryException("Invalid unit code : " + unit_code);
    }

    // Create the Tile
    switch (tile_code) {
        case TileEnum::T_OCEAN:
            tile = std::make_shared<TileScenery>(Biome::OCEAN);
            break;
        case TileEnum::T_FOREST:
            tile = std::make_shared<TileScenery>(Biome::FOREST);
            break;
        case TileEnum::T_NOOWN:
            tile = std::make_shared<TileUnowned>(unit);
            break;
        case TileEnum::T_P1:
            tile = std::make_shared<TilePlayer>(0, unit);
            break;
        case TileEnum::T_P2:
            tile = std::make_shared<TilePlayer>(1, unit);
            break;
        case TileEnum::T_P3:
            if(nb_players < 3)
                throw FactoryException("less than 3 players for this map no Tile should belong to player 3");
            tile = std::make_shared<TilePlayer>(2, unit);
            break;
        case TileEnum::T_P4:
            if(nb_players < 4)
                throw FactoryException("less than 4 players for this map no Tile should belong to player 4");
            tile = std::make_shared<TilePlayer>(3, unit);
            break;
        default:
            throw FactoryException("Invalid tile code : |" + tile_code + '|' );
    }
    return tile;

}

void TFactory::set_tile_pos(shrTile tile, short x, short y, int numCol, int numLines) {
    tile->set_index_grid({x,y});
    tile->set_num_grid(numCol,numLines);
}

bool TFactory::upgrade_subject(shrUnit unit) {
    auto strength = unit->get_strength();
    if(strength >= 4) // hero can't be upgraded further
        return false;
    unit->set_strength( strength + 1 );
    unit->set_upkeep( unit->get_upkeep()*3 );
    return true;
}

void TFactory::copy_pos_infos(shrTile copied,shrTile dest) {
    dest->set_centroid(copied->get_centroid());
    dest->set_index_grid(copied->get_index_grid());
    dest->set_num_grid(copied->get_num_col(),copied->get_num_lines());
    return;
}

void TFactory::overtake(shrTile taking, std::shared_ptr<vecShrTile> terrain,int takenIndex) {
    shrTile targetTile = (*terrain)[takenIndex];
    if(targetTile->get_player() == Players::NPC) {
        shrUnit ut = taking->get_unit();
        (*terrain)[takenIndex].reset(new TilePlayer(taking->get_player(),ut));
        copy_pos_infos(targetTile,(*terrain)[takenIndex]);

        taking->set_unit(nullptr);
        ut->disable_move();
    } else {
        Players ruling = taking->get_player();
        targetTile->set_player(ruling);
        targetTile->set_color(static_cast<ColorEnum>((ColorEnum::COLOR1 + (ruling*GAP_COLOR_PLAYER))) );
    
        shrUnit ut = taking->get_unit();
        targetTile->set_unit(ut);
        taking->set_unit(nullptr);
        ut->disable_move();
    }

} 

