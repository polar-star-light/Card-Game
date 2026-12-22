//---------------------------------------------------------------------------------------------------------------------
//
// Class Game;
// Central class of the program;
// Contains the most functions needed for the game process;
//
// Group: Guli Toni
//
// Author: Ivanova Polina, Reisner Lorenz, Zweibrot Alexander
//---------------------------------------------------------------------------------------------------------------------
// 
#ifndef GAME_HPP
#define GAME_HPP

#include <vector>
#include <string>
#include "Command.hpp"
#include "ConfigParser.hpp"
#include "Gameboard.hpp"
#include "Spell.hpp"
#include "Utils.hpp"

class Creature;
class Player;

class Game
{
  private:
    ConfigParser config_;
    Command command_;
    GameBoard board_;
    std::vector<Player> players_;
    std::map<std::string, Creature> all_creatures_;
    std::map<std::string, Spell> all_spells_;
    bool game_over_;
    int mana_pool_size_;
    int round_counter_;
    int current_attacker_;
    int current_defender_;
    int max_rounds_;
    int winner_id_;
    std::string game_config_path_;

    // idea of using unique pointers for players was elaborated with ChatGpt
    std::unique_ptr<Player> player1_;
    std::unique_ptr<Player> player2_;
  
    
    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Creates a map of Creatures and their IDs
    //
    // 
    // @param 
    // @return std::map<std::string, Creature> map of creatures and their IDs
    // 
    std::map<std::string, Creature> initializeAllCreature();


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Creates a map of Spells and their IDs
    //
    // 
    // @param 
    // @return std::map<std::string, Spell> map of spells and their IDs
    // 
    std::map<std::string, Spell> initializeAllSpellCards();

    bool board_printing_enabled_ = true;

    public:
    
    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Constructor for Game object;
    //
    // @param std::string& game_config_path
    // @param std::string& message_config_path
    // 
    Game(const std::string& gameConfigPath, const std::string& messageConfigPath);

    
    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Getter for a Creature by name
    //
    // @param std::string& name of a Creature
    // @return reference to creature
    const Creature& getCreature(const std::string& name) const;


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Getter for configuration of the game
    //
    // @param
    // @return configParser config
    const ConfigParser& getConfig() const { return config_; }


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Get Spell by name
    //
    // @param std::string& name of Spell
    // @return reference for Spell
    const Spell& getSpell(const std::string& name) const;


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Getter for mana pool size 
    //
    // @param
    // @return int for mana pool size 
    int getManaPoolSize() const { return mana_pool_size_; }


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Getter for current attacker ID
    //
    // @param
    // @return int for ID of current attacker
    int getCurrentAttacker() const { return current_attacker_; }


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Getter for Player 1
    //
    // @param
    // @return Player 1
    Player& getPlayer1() { return *player1_; }


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Getter for Player 2
    //
    // @param
    // @return Player 2
    Player& getPlayer2() { return *player2_; }


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Increases mana pull size based on round count
    //
    // @param Game& game
    // @return 
    void adjustMana(Game& game);


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Prints the start sequence of the game, hands out Cards for each Player, starts the nextRound()
    //
    // @param
    // @return 
    void start();


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Manages process of the game, runs phases, switches defender and attacker;
    //
    // Prints the end game message into the file
    //
    // @param
    // @return 
    void nextRound();


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Prints round borders, hands out cards to Players, adjusts mana
    //
    // @param
    // @return 
    void prepareRound();


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Plays a phase for a Player based on player ID
    //
    // Executes commands of Player
    // @param int Player ID
    // @return 
    void playPhase(int player_id);


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Getter for current defender player
    //
    // @param
    // @return player ID of current defender
    int getCurrentDefender() const { return current_defender_; }


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Checks whether board printing is ebabled
    //
    // @param
    // @return true if enabled, false if disabled
    bool isBoardPrintingEnabled() const;


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Switch status of board printing (enabled / disabled)
    //
    // @param
    // @return 
    void toggleBoardPrinting();


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Getter for game board
    //
    // @param
    // @return game board of the game
    GameBoard& getBoard();


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Getter for ID of current player
    //
    // @param
    // @return ID of current player
    int getCurrentPlayerId() const;


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Calculates the Player ID of the opponent based on Player ID
    //
    // @param int player ID
    // @return player ID of the opponent player
    int getOpponentId(int player_id) const;


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Getter for Player based on the given ID
    //
    // @param int player ID
    // @return Player
    Player& getPlayerById(int id);


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // checks whether the given Card ID string is an ID of a valid Card
    //
    // @param std::string card ID
    // @return true if valid, false if invalid
    bool isCardIdValid(const std::string& id) const;


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Checks the condition on round count, both Players' health and decides whether there is a winner
    //
    // Prints Congratulation message if there is a winner
    // @param
    // @return true if conditions for a winner selection met, false if there is no winner and the game should go on
    bool checkWinner();


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Getter for game_over_ private member
    //
    // @param
    // @return bool game_over_
    bool isGameOver() const { return game_over_; }


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Setter for game_over_ private member
    //
    // @param bool value to set
    // @return 
    void setGameOver(bool value) { game_over_ = value; }


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Creates Card objects from the given string of card IDs
    //
    // @param std::string& card IDs
    // @return std::vector<std::shared_ptr<Card>> vector of Cards
    std::vector<std::shared_ptr<Card>> createCards(const std::string& card_strings);

    
    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Setter for round_counter_ private member
    //
    // @param 
    // @return round_counter of the game
    int getRoundCount() { return round_counter_; }
};

#endif

