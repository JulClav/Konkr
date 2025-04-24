#include "PlayerHelper.hpp"

/****************************
    Class PlayerHelper
****************************/
PlayerHelper::PlayerHelper(int nbOfPlayer,const shrTerrain& terrain){
    _rewindMemory = std::make_unique<std::vector<Turn>>();
    _nbPlayers = nbOfPlayer;
    _numTurn = 0;

    _players = std::make_shared<std::vector<std::shared_ptr<Player>>>();
    _players->resize(nbOfPlayer);
    
    for(int i=nbOfPlayer-1; i>=0; --i){
        (*_players)[i] = std::make_shared<Player>(i,(*_players)[(i+1)%nbOfPlayer], terrain);
        (*_players)[i]->set_name("Player"+std::to_string(i+1));

        // (*_players)[i]->set_color(static_cast<ColorEnum>((i*GAP_COLOR_PLAYER)+COLOR1));

        // (*_players)[i]->set_next_player();
    }
    for( const shrTile& tile : *terrain){
        if(tile->get_unit_type() == UT::CITY)
            (*_players)[tile->get_player()]->add_city(tile);
    }
}

Player::Player(int8_t id, std::weak_ptr<Player> ptrNextPlayer, const shrTerrain& terrain)
:
    _id{id},
    _color{static_cast<ColorEnum>((id*GAP_COLOR_PLAYER)+COLOR1)},
    _nextPlayer{ptrNextPlayer}
{
    _cities = std::make_shared<vecShrTile>();
}

void Player::remove_city(const shrTile& city ) {
    auto cityIt = std::remove((*_cities).begin(),(*_cities).end(),city);
    _cities->erase(cityIt, (*_cities).end());
}