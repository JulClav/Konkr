#include "PlayerHandler.hpp"

PlayerHandler::PlayerHandler(int nbOfPlayer){
    _rewindMemory = std::make_unique<std::vector<Turn>>();
    _nbPlayers = nbOfPlayer;
    _players = std::make_unique<std::vector<std::shared_ptr<Player>>>();
}

PlayerHandler::~PlayerHandler(){}

void PlayerHandler::new_turn(){
    _numTurn++;
    _rewindMemory->clear();
}


int8_t PlayerHandler::get_nb_players(){return _nbPlayers;}

long int PlayerHandler::get_num_turn(){return _numTurn;}

std::unique_ptr<std::vector<Turn>>& PlayerHandler::get_rewind_memory(){return _rewindMemory;}

void PlayerHandler::add_rewind_memory(Turn numTurn){_rewindMemory->push_back(numTurn);}




Player::Player(ColorEnum color, std::weak_ptr<Player> ptrNextPlayer){
    _color = color;
    _nextPlayer = ptrNextPlayer;
}

Player::~Player(){}

ColorEnum Player::get_color(){return _color;}
std::weak_ptr<Player> Player::get_next_player(){return _nextPlayer;}

void Player::is_conquered(){_isKonkr = true;}

bool Player::get_is_conquered(){return _isKonkr;}