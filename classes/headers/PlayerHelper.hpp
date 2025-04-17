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
        ~PlayerHelper();


        void new_turn();

        std::shared_ptr<Player> get_player(int8_t id);

        std::shared_ptr<std::vector<std::shared_ptr<Player>>> get_players();

        int8_t get_nb_players();

        long int get_num_turn();

        std::unique_ptr<std::vector<Turn>> get_rewind_memory();
        
        void set_rewind_memory(std::unique_ptr<std::vector<Turn>> rewindMemory);
        
        void add_rewind_memory(Turn numTurn);

    private:
        int8_t _nbPlayers = 0;

        long int _numTurn = 1;

        std::unique_ptr<std::vector<Turn>> _rewindMemory;
        std::shared_ptr<std::vector<std::shared_ptr<Player>>> _players;

};

class Player{
    public:
        Player(ColorEnum color, std::weak_ptr<Player> ptrNextPlayer);
        Player();

        ~Player();

        void is_conquered();


        ColorEnum get_color();
        std::weak_ptr<Player> get_next_player();
        bool get_is_conquered();
        std::string get_name();
        
        void set_name(std::string name);
        void set_color(ColorEnum color);
        void set_next_player(std::weak_ptr<Player> nextPlayer);
    
    private:
        std::string _name;
        ColorEnum _color;
        bool _isKonkr = false;
        std::weak_ptr<Player> _nextPlayer;
};

#endif