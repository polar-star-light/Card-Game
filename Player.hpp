//---------------------------------------------------------------------------------------------------------------------
//
// Class Player
// 
// Manages card hand, deck, gameboard
//
// Group: Guli Toni
//
// Author: Ivanova Polina, Reisner Lorenz, Zweibrot Alexander
//---------------------------------------------------------------------------------------------------------------------
// 
#ifndef PLAYER_HPP
#define PLAYER_HPP

#include <iostream>
#include <string>
#include <vector>
#include <memory>

#include "Card.hpp"
#include "Trait.hpp"
#include "Utils.hpp"
#include "ConfigParser.hpp"

class GameBoard;
class Game;
class Creature;

class Player
{
  private:
    std::string name_;
    int player_id_;
    int health_;
    int mana_;
    std::vector<std::shared_ptr<Card>> deck_;
    std::vector<std::shared_ptr<Card>> hand_;
    std::vector<std::shared_ptr<Card>> graveyard_;

    bool prohibit_redraw_ = false;
  
  public:
    
    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Constructor for Player objects
    //
    // @param std::string name
    // @param int player's ID
    // @param int base health
    // @param int mana
    // @param std::vector<std::shared_ptr<Card>>& card deck 
    // @param std::vector<std::shared_ptr<Card>>& card hand
    // @param std::vector<std::shared_ptr<Card>>& graveyard for cards
    // @return 
    Player(std::string name, int player_id, int health, int mana,
    std::vector<std::shared_ptr<Card>>& deck,
    std::vector<std::shared_ptr<Card>>& hand,
    std::vector<std::shared_ptr<Card>>& graveyard);


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Deleted copy constructor for Player
    //
    // @param
    // @return
    Player(const Player&) = delete;

    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Default destructor for Player
    //
    // @param
    // @return
    ~Player() = default;


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Getter for name
    //
    // @param
    // @return name string
    std::string getName() const;

    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Getter for health amount
    //
    // @param
    // @return health amount of player
    int getHealth() const;

    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Getter for mana amount
    //
    // @param
    // @return mana amount of player
    int getMana() const;

    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Calculates current number of cards in player's deck
    //
    // @param
    // @return current deck size 
    int getDeckSize() const;

    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Calculates current number of cards in player's graveyard
    //
    // @param
    // @return current graveyard size
    int getGraveyardSize() const;

     //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Getter for Player's ID
    //
    // @param
    // @return number of player's ID
    int getPlayerId() const;

     //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Getter for Player's deck
    //
    // @param
    // @return std::vector<std::shared_ptr<Card>>& vector of deck cards
    std::vector<std::shared_ptr<Card>>& getDeck();

    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Getter for Player's hand
    //
    // @param
    // @return std::vector<std::shared_ptr<Card>>& vector of hand cards
    std::vector<std::shared_ptr<Card>>& getHand();

    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Getter for Player's graveyard
    //
    // @param
    // @return std::vector<std::shared_ptr<Card>>& vector of graveyard cards
    std::vector<std::shared_ptr<Card>>& getGraveyard();
  
    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Setter for current health 
    //
    // @param int new health amount
    // @return 
    void setHealth(int new_health);

    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Setter for current mana
    //
    // @param int new mana amount
    // @return 
    void setMana(int new_mana);

    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Decreases health by given amount
    //
    // @param int amount to add
    // @return 
    void decreaseHealth(int amount);

    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Increases mana by given amount
    //
    // @param int amount to add
    // @return 
    void increaseMana(int amount);

    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Decreases mana by given amount
    //
    // @param int amount to substract
    // @return 
    void decreaseMana(int amount);

    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Adds given Card to player's graveyard
    //
    // @param std::shared_ptr<Card> card to add to graveyard
    // @param GameBoard& game board 
    // @return 
    void addToGraveyard(std::shared_ptr<Card> card, GameBoard& game_board);

    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Prints all cards from a given vector, calls printCardLine() for each line of cards
    //
    // @param std::vector<std::shared_ptr<Card>>& vector of cards to print
    // @return 
    void printCards(const std::vector<std::shared_ptr<Card>>& cards) const;

    
    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Prints cards from graveyard in specific format
    //
    // @param
    // @return 
    void printGraveyard() const;

    
    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Draws Card from Player's deck and puts it in Player's hand
    //
    // @param
    // @return 
    void drawCard();

    
    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // For command Redraw; Clears Player's current hand and adds there new cards from deck
    //
    // @param ConfigParser& config parser
    // @return 
    void redrawCards(const ConfigParser& config_parser);


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Looks for given Card by Card ID in Player's hand
    //
    // @param std::string& Card ID
    // @return true if card found, false if card not in hand
    bool hasCardInHand(const std::string& card_id) const;


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Looks for given Card by Card ID in Player's hand and returns it
    //
    // @param std::string& Card ID
    // @return Card pointer
    std::shared_ptr<Card> getCardFromHand(const std::string& card_id) const;


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Removes Card from Player's hand by given Card ID
    //
    // @param std::string& Card ID
    // @return 
    void removeCardFromHand(const std::string& card_id);


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Looks for Card in Player's graveyard by Card ID
    //
    // @param std::string& Card ID
    // @return true if card found, false if card not in graveyard
    bool findCardInGraveyard(const std::string& card_id) const;


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Looks for Creature in Graveyard by Creature ID and returns it
    //
    // @param std::string& target Creature ID
    // @return Creature pointer
    std::shared_ptr<Creature> getCreatureFromGraveyard(const std::string& target);


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Adds given Creature to the end of the Player's hand
    //
    // @param std::shared_ptr<Creature> creature to add
    // @return 
    void addCreatureToHand(std::shared_ptr<Creature> creature);


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Getter for prohibit_redraw_ private member of Player
    //
    // @param
    // @return prohibit_redraw_ private member
    bool getProhibitRedraw() { return prohibit_redraw_; }


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Setter for prohibit_redraw_ private member of Player
    //
    // @param bool value to set
    // @return 
    void setProhibitRedraw(bool value) { prohibit_redraw_ = value; }

};

#endif
