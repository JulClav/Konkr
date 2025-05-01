#ifndef PlayerHelper_HPP
#define PlayerHelper_HPP

#include <cstdint>
#include <string>
#include <globalInclude.hpp>
#include "Tile.hpp"

using Turn = i16Point;

class Player{
    public:
        Player(int8_t id, std::weak_ptr<Player> ptrNextPlayer, const shrTerrain& terrain);

        ~Player() = default;


        ColorEnum get_color() const { return _color; }
        std::weak_ptr<Player> get_next_player() const{ return _nextPlayer; }
        bool get_is_conquered() const{ return _cities->empty(); }
        std::string get_name() const { return _name; }
        int8_t get_id() const { return _id; }
        std::string get_expression() const { return _texExpressionFace; }
        std::shared_ptr<vecShrTile> get_cities() { return _cities; }

        void set_name(std::string name){ _name = name; }
        void set_color(ColorEnum color){ _color = color; }
        void set_next_player(std::weak_ptr<Player> nextPlayer){ _nextPlayer = nextPlayer; }
        void add_city(shrTile city){ _cities->push_back(city); }
        void set_expression(std::string name){ _texExpressionFace = name; }
        void remove_city(const shrTile& city);
    
    private:
        std::string _name;
        const int8_t _id;
        ColorEnum _color;
        std::weak_ptr<Player> _nextPlayer;
        std::shared_ptr<vecShrTile> _cities;
        std::string _texExpressionFace = "";
};


class PlayerHelper{
    public:
        /// @brief Constructor of the class
        PlayerHelper(int nbOfPlayer, const shrTerrain& terrain);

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

        long int get_current_player(){return _numTurn%_nbPlayers;}

        std::unique_ptr<std::vector<Turn>> get_rewind_memory(){return std::move(_rewindMemory);}
        
        void add_rewind_memory(Turn numTurn){_rewindMemory->push_back(numTurn);}

        ColorEnum get_current_player_color(){
        
            return get_player(get_current_player())->get_color();
        }
        

    private:
        int8_t _nbPlayers = 0;

        long int _numTurn = 0;

        std::unique_ptr<std::vector<Turn>> _rewindMemory;
        std::shared_ptr<std::vector<std::shared_ptr<Player>>> _players;

};

#endif