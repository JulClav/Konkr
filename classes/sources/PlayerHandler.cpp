#include "PlayerHandler.hpp"

PlayerHandler::PlayerHandler(int nbOfPlayer){
    _rewindMemory = std::make_unique<std::vector<Turn>>();
    _nbPlayers = nbOfPlayer;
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
