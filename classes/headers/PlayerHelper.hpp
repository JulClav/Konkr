#ifndef PlayerHelper_HPP
#define PlayerHelper_HPP

#include <cstdint>
#include <string>
#include <globalInclude.hpp>

using Turn = i16Point;
class Player;

class PlayerHelper{
    public:
        /// @brief Constructor of the class
        PlayerHelper(int nbOfPlayer);

        /// @brief Destructor of the class
        ~PlayerHelper() = default;


        void new_turn(){
            _numTurn++;
            _rewindMemory->clear();
        }
        
        std::shared_ptr<Player> get_player(int8_t id){return (*_players)[id];}

        std::shared_ptr<std::vector<std::shared_ptr<Player>>> get_players(){return _players;}

        int8_t get_nb_players(){return _nbPlayers;}

        long int get_num_turn(){return _numTurn;}

        long int get_current_playing_player(){return _numTurn%_nbPlayers;}

        std::unique_ptr<std::vector<Turn>> get_rewind_memory(){return std::move(_rewindMemory);}

        
        void add_rewind_memory(Turn numTurn){_rewindMemory->push_back(numTurn);}

    private:
        int8_t _nbPlayers = 0;

        long int _numTurn = 0;

        std::unique_ptr<std::vector<Turn>> _rewindMemory;
        std::shared_ptr<std::vector<std::shared_ptr<Player>>> _players;

};

class Player{
    public:
        Player(ColorEnum color, std::weak_ptr<Player> ptrNextPlayer){
            _color = color;
            _nextPlayer = ptrNextPlayer;
        }

        Player(){}

        ~Player() = default;

        void is_conquered(){_isKonkr = true;}


        ColorEnum get_color(){return _color;}
        std::weak_ptr<Player> get_next_player(){return _nextPlayer;}

        bool get_is_conquered(){return _isKonkr;}
        std::string get_name(){return _name;}
        
        void set_name(std::string name){_name = name;}
        void set_color(ColorEnum color){_color = color;}
        void set_next_player(std::weak_ptr<Player> nextPlayer){_nextPlayer = nextPlayer;}
    
    private:
        std::string _name;
        ColorEnum _color;
        bool _isKonkr = false;
        std::weak_ptr<Player> _nextPlayer;
};

#endif