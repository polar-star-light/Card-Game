

#ifndef GAMEBOARD_HPP
#define GAMEBOARD_HPP

#include <iostream>
#include <string>
#include <vector>
#include "Creature.hpp"
#include "Card.hpp"
#include "Player.hpp"
#include "ConfigParser.hpp"


class GameBoard
{
  private:
    std::map<std::string, std::shared_ptr<Creature>> field_zone_player1_;
    std::map<std::string, std::shared_ptr<Creature>> field_zone_player2_;
    std::map<std::string, std::shared_ptr<Creature>> battle_zone_player1_;
    std::map<std::string, std::shared_ptr<Creature>> battle_zone_player2_;
    std::vector<Creature> battle_zone_;
    const ConfigParser& config_;

  public:
//---------------------------------------------------------------------------------------------------------------------
///
/// Constructs a GameBoard instance and initializes it with a configuration reference.
///
/// @param config. Reference to the ConfigParser
//---------------------------------------------------------------------------------------------------------------------
    GameBoard(const ConfigParser& config) : config_(config) {};


//---------------------------------------------------------------------------------------------------------------------
///
/// Copy constructor for the GameBoard class.
///
/// @param other The Gameboard object to copy from.
//---------------------------------------------------------------------------------------------------------------------
    GameBoard(const GameBoard& other) = default;


//---------------------------------------------------------------------------------------------------------------------
///
/// Destructor for the GameBoard class.
//---------------------------------------------------------------------------------------------------------------------
    ~GameBoard() = default;


//---------------------------------------------------------------------------------------------------------------------
///
/// Prints the current game board
///
/// @param current_attacker. ID of the player who is currently the attacker
/// @param current_defender. ID of the player who is currently the defender
//
    void printBoard(int current_attacker, int current_defender) const;


//---------------------------------------------------------------------------------------------------------------------
///
/// Prints the field or battle zone of a specific player
///
/// @param player. ID of the player whose zone should be printed
/// @param is_field. true for field zone, false for battle zone
//
    void printZone(int player, bool is_field) const;


//---------------------------------------------------------------------------------------------------------------------
///
/// Returns the creature in the given field slot of the specified player
///
/// @param player_id. ID of the player
/// @param index. Index of the field slot
///
/// @return a shared pointer of the Creature
//
    std::shared_ptr<Creature> field(int player_id, int index) const;


//---------------------------------------------------------------------------------------------------------------------
///
/// Returns the creature in the given battle slot of the specified player
///
/// @param player_id. ID of the player
/// @param index. Index of the battle slot
///
/// @return a shared pointer of the Creature
//
    std::shared_ptr<Creature> battle(int player_id, int index) const;


//---------------------------------------------------------------------------------------------------------------------
///
/// Checks whether a given slot string matches a valid slot format
///
/// @param slot. slot string
///
/// @return true if the slot is valid, false otherwise
//
    static bool isValidSlot(std::string& slot);


//---------------------------------------------------------------------------------------------------------------------
///
/// Checks whether a specific slot is empty for the given player
///
/// @param slot. slot string
/// @param player_id. ID of the player
///
/// @return true if the slot is empty, false otherwise
//
    bool isSlotEmpty(const std::string& slot, int player_id);


//---------------------------------------------------------------------------------------------------------------------
///
/// Places a creature into the specified slot for the given player
///
/// @param slot. slot string
/// @param player_id. ID of the player
/// @param creature. Pointer to the creature to be placed
//
    void placeCreature(const std::string& slot, int player_id, std::shared_ptr<Creature> creature);


//---------------------------------------------------------------------------------------------------------------------
///
/// Retrieves a creature from a specific field slot
///
/// @param player_id. ID of the player
/// @param slot. String of the field slot
///
/// @return shared pointer to the creature in the slot
//
    std::shared_ptr<Creature> getCreatureFromFieldSlot(int player_id, const std::string& slot) const;


//---------------------------------------------------------------------------------------------------------------------
///
/// Retrieves a creature from a specific battle slot
///
/// @param player_id. ID of the player
/// @param slot. String of the field slot
///
/// @return shared pointer to the creature in the slot
//
    std::shared_ptr<Creature> getCreatureFromBattleSlot(int player_id, const std::string& slot) const;


//---------------------------------------------------------------------------------------------------------------------
///
/// Checks whether a specific battle slot is empty
///
/// @param player_id. ID of the player
/// @param slot. string of the battle slot
///
/// @return true if the slot is empty, false otherwise
//
    bool isBattleSlotEmpty(int player_id, const std::string& slot) const;


//---------------------------------------------------------------------------------------------------------------------
///
/// Moves a creature from a field slot to a battle slot
///
/// @param player_id. ID of the player
/// @param field_slot. field slot string
/// @param battle_slot. battle slot string
//
    void moveCreatureToBattleZone(int player_id, const std::string& field_slot, const std::string& battle_slot);


//---------------------------------------------------------------------------------------------------------------------
///
/// Removes the creature from a specific battle slot
///
/// @param slot. battle slot string
/// @param player_id. ID of the player
//
    void removeCreatureFromBattleSlot(const std::string& slot, int player_id);

    void removeCreatureFromFieldSlot(const std::string& slot, int player_id);


//---------------------------------------------------------------------------------------------------------------------
///
/// Removes a creature from the board entirely
///
/// @param card. pointer to the card to be removed
/// @param player_id. ID of the player owning the card
//
    void removeCreature(std::shared_ptr<Card> card, int player_id);


//---------------------------------------------------------------------------------------------------------------------
///
/// Returns all creatures currently on the board for the given player
///
/// @param player. ID of the player
///
/// @return vector of all creature pointers belonging to the player
//
    std::vector<std::shared_ptr<Creature>> getCreatures(int player) const;


//---------------------------------------------------------------------------------------------------------------------
///
/// Creates and places a clone of the given creature onto the board
///
/// @param player_id. ID of the player receiving the clone
/// @param creature. Pointer to the original creature being cloned
//
    void cloneCreature(int player_id, std::shared_ptr<Creature> creature);


//---------------------------------------------------------------------------------------------------------------------
///
/// Removes a creature from the field zone by its ID
///
/// @param creature_id. Unique string identifier of the creature
/// @param player_id. ID of the player owning the creature
//
    void removeCreatureFromField(const std::string& creature_id, int player_id);


//---------------------------------------------------------------------------------------------------------------------
///
/// Places a revived creature back onto the field if possible
///
/// @param player_id. ID of the player the creature belongs to
/// @param creature. Pointer to the creature being revived
///
/// @return true if placement was successful, false otherwise
//
    bool placeRevivedCreature(int player_id, std::shared_ptr<Creature> creature);


//---------------------------------------------------------------------------------------------------------------------
///
/// Returns the battle zone map of the specified player
///
/// @param player_id. ID of the player (1 or 2)
///
/// @return map of battle slot labels to creature pointers
//
    std::map<std::string, std::shared_ptr<Creature>> getBattleZone(int player_id) const;

//---------------------------------------------------------------------------------------------------------------------
///
/// Returns the field zone map of the specified player
///
/// @param player_id. ID of the player (1 or 2)
///
/// @return map of field slot labels to creature pointers
//
    std::map<std::string, std::shared_ptr<Creature>> getFieldZone(int player_id) const;
};

#endif