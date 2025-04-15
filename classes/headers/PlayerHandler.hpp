#ifndef PLAYERHANDLER_HPP
#define PLAYERHANDLER_HPP

#include <cstdint>
#include <globalInclude.hpp>

using Turn = i16Point;
class Player;

class PlayerHandler{
    public:
        /// @brief Constructor of the class
        PlayerHandler(int nbOfPlayer);

        /// @brief Destructor of the class
        ~PlayerHandler();


        void new_turn();


        int8_t get_nb_players();

        long int get_num_turn();

        std::unique_ptr<std::vector<Turn>>& get_rewind_memory();
        
        void add_rewind_memory(Turn numTurn);

    private:
        int8_t _nbPlayers = 0;

        long int _numTurn = 1;

        std::unique_ptr<std::vector<Turn>> _rewindMemory;
        std::unique_ptr<std::vector<std::shared_ptr<Player>>> _players;

};

class Player{
    public:
        Player(ColorEnum color, std::weak_ptr<Player> ptrNextPlayer);

        ~Player();

        ColorEnum get_color();
        std::weak_ptr<Player> get_next_player();

        void is_conquered();

        bool get_is_conquered();
    
    private:
        ColorEnum _color;
        bool _isKonkr = false;
        std::weak_ptr<Player> _nextPlayer;
};

#endif