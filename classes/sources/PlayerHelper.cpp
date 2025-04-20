#include "PlayerHelper.hpp"

/****************************
    Class PlayerHelper
****************************/
PlayerHelper::PlayerHelper(int nbOfPlayer){
    _rewindMemory = std::make_unique<std::vector<Turn>>();
    _nbPlayers = nbOfPlayer;

    _players = std::make_shared<std::vector<std::shared_ptr<Player>>>();
    _players->resize(nbOfPlayer);
    
    for(int i=nbOfPlayer-1; i>=0; --i){
        (*_players)[i] = std::make_shared<Player>();
        (*_players)[i]->set_name("Player"+std::to_string(i+1));

        (*_players)[i]->set_color(static_cast<ColorEnum>((i*GAP_COLOR_PLAYER)+COLOR1));

        (*_players)[i]->set_next_player((*_players)[(i+1)%nbOfPlayer]);
    }
}
