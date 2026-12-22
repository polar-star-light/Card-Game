//--------------------------------------------------------------------------------------------------------------------- 
// 
// Spell.hpp
// 
// Group: Guli Toni 
// 
// Author: Ivanova Polina, Reisner Lorenz, Zweibrot Alexander 
//--------------------------------------------------------------------------------------------------------------------- 
// 

#ifndef SPELL_HPP
#define SPELL_HPP

#include "Card.hpp"
#include "Utils.hpp"
#include "Player.hpp"

class Game;

enum class SpellType
{
  GENERAL,
  TARGET,
  GRAVEYARD
};  

class Spell : public Card
{
  private:
    SpellType type_;

  public:
//--------------------------------------------------------------------------------------------------------------------- 
/// 
/// Constructor for the Spell class. Initializes a spell with mana cost, ID, name, and type. 
/// Also calls the card initializer as Spell is a derived class. 
///
/// @param mana_cost The mana cost of the spell. 
/// @param id The unique identifier for the spell. 
/// @param name The name of the spell. 
/// @param type The type of the spell. 
//--------------------------------------------------------------------------------------------------------------------- 
    Spell(int mana_cost, const std::string& id, const std::string& name, SpellType type)
          : Card(mana_cost, id, name), type_(type) {}


//--------------------------------------------------------------------------------------------------------------------- 
/// 
/// Copy constructor for the Spell class. 
/// 
/// @param other The Spell object to copy from. 
//--------------------------------------------------------------------------------------------------------------------- 
    Spell(const Spell&) = default;


//--------------------------------------------------------------------------------------------------------------------- 
/// 
/// Destructor for the Spell class. 
//--------------------------------------------------------------------------------------------------------------------- 
    ~Spell() = default;


//--------------------------------------------------------------------------------------------------------------------- 
/// 
/// Card details are printed her line by line. 
/// 
/// @param line The line number to print. 
/// @return A string representing the specified line of the card's details. 
//--------------------------------------------------------------------------------------------------------------------- 
    std::string printCardLine(int line) const override;


//--------------------------------------------------------------------------------------------------------------------- 
/// 
/// Getter for type of the spell. 
/// 
/// @return The type of the spell as a SpellType. 
//--------------------------------------------------------------------------------------------------------------------- 
    SpellType getSpellType() const { return type_; }


//--------------------------------------------------------------------------------------------------------------------- 
/// 
/// Returns the card type as a string. 
/// 
/// @return A string representing the card type. 
//--------------------------------------------------------------------------------------------------------------------- 
    std::string returnCardType() const override { return "Spell"; }


//--------------------------------------------------------------------------------------------------------------------- 
/// 
/// Applies a general spell to creatures. It is differentiatet between opponend being hit or current player.
/// 
/// @param game The game object for further creature handling. 
/// @param player_id The Id of the player casting the spell. 
//--------------------------------------------------------------------------------------------------------------------- 
    void applyGeneralSpell(Game& game, int player_id);


//--------------------------------------------------------------------------------------------------------------------- 
/// 
/// Applies a target spell to a determined target and player. 
/// 
/// @param game The game object. 
/// @param player_id The Id of the player that is targeted by the spell. 
/// @param target The target of the spell. 
/// @param command_player The Id of the player entering the command. 
//--------------------------------------------------------------------------------------------------------------------- 
    void applyTargetSpell(Game& game, int player_id, const std::string& target, int command_player);


//--------------------------------------------------------------------------------------------------------------------- 
/// 
/// Casts a graveyard spell to the determined player. 
/// 
/// @param game The game object for further handling. 
/// @param player_id The Id of the player casting the spell. 
/// @param target The target of the spell. 
//--------------------------------------------------------------------------------------------------------------------- 
    void applyGraveyardSpell(Game& game, int player_id, const std::string& target);


//--------------------------------------------------------------------------------------------------------------------- 
/// 
/// Sets a mana cost for some spells where it is necessary. 
/// 
/// @param new_mana_cost The new mana cost to set. 
//--------------------------------------------------------------------------------------------------------------------- 
    void setManaCost(int new_mana_cost);
};

#endif
