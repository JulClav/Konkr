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

PlayerHelper::~PlayerHelper(){}

void PlayerHelper::new_turn(){
    _numTurn++;
    _rewindMemory->clear();
}


int8_t PlayerHelper::get_nb_players(){return _nbPlayers;}

std::shared_ptr<Player> PlayerHelper::get_player(int8_t id){
    return (*_players)[id];
}

long int PlayerHelper::get_num_turn(){return _numTurn;}

std::unique_ptr<std::vector<Turn>> PlayerHelper::get_rewind_memory(){return std::move(_rewindMemory);}

std::shared_ptr<std::vector<std::shared_ptr<Player>>> PlayerHelper::get_players(){return _players;}

void PlayerHelper::set_rewind_memory(std::unique_ptr<std::vector<Turn>> rewindMemory){_rewindMemory = std::move(rewindMemory);}

void PlayerHelper::add_rewind_memory(Turn numTurn){_rewindMemory->push_back(numTurn);}



/****************************
        Class Player
****************************/
Player::Player(ColorEnum color, std::weak_ptr<Player> ptrNextPlayer){
    _color = color;
    _nextPlayer = ptrNextPlayer;
}

Player::Player(){}


Player::~Player(){}

ColorEnum Player::get_color(){return _color;}
std::weak_ptr<Player> Player::get_next_player(){return _nextPlayer;}

void Player::is_conquered(){_isKonkr = true;}

bool Player::get_is_conquered(){return _isKonkr;}

std::string Player::get_name(){return _name;}
        
void Player::set_name(std::string name){_name = name;}

void Player::set_color(ColorEnum color){_color = color;}

void Player::set_next_player(std::weak_ptr<Player> nextPlayer){_nextPlayer = nextPlayer;}