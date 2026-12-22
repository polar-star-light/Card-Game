//---------------------------------------------------------------------------------------------------------------------
//
// Battle.hpp
// Battle class with all needed functions to execute the battle.
//
// Group: Guli Toni
//
// Author: Ivanova Polina, Reisner Lorenz, Zweibrot Alexander
//---------------------------------------------------------------------------------------------------------------------
//

#ifndef BATTLE_HPP
#define BATTLE_HPP

#include "Game.hpp"

class Battle
{
  public:
//---------------------------------------------------------------------------------------------------------------------
///
/// Executes the full battle phase logic and calls other functions for it.
///
/// @param game. The game object
//
    static void runBattlePhase(Game& game);

  private:
//---------------------------------------------------------------------------------------------------------------------
///
/// Looks for Creatures and processes the attack logic for a specific battle slot
///
/// @param game. The game object
/// @param index. The slot index
//
    static void handleSlot(Game& game, int index);


//---------------------------------------------------------------------------------------------------------------------
///
/// Handles a direct attack on the opponent player when there is no defending creature
///
/// @param game. The game object
/// @param attacker. Pointer to the attacker creature
//
    static void handleDirectHit(Game& game, std::shared_ptr<Creature> attacker);


//---------------------------------------------------------------------------------------------------------------------
///
/// Resolves a combat between an attacking and a defending creature
///
/// @param game. The game object
/// @param attacker. Pointer to the attacker creature
/// @param defender. Pointer to the defender creature
/// @param attacker_id. The player id of the current attacker
/// @param defender_id. The player id of the current defender
//
    static void resolveFight(Game& game, std::shared_ptr<Creature> attacker, std::shared_ptr<Creature> defender,
    int attacker_id, int defender_id);


//---------------------------------------------------------------------------------------------------------------------
///
/// Performs attack with traits and damage handling.
///
/// @param game. The game object
/// @param attacker. Pointer to the attacker creature
/// @param defender. Pointer to the defender creature
/// @param attacker_id. The player id of the current attacker
/// @param defender_id. The player id of the current defender
/// @param label. Label of the attack
//
    static void executeAttack(Game& game, std::shared_ptr<Creature> attacker, std::shared_ptr<Creature> defender,
    int attacker_id, int defender_id, const std::string& label);


//---------------------------------------------------------------------------------------------------------------------
///
/// Removes temporary creatures from a player
///
/// @param game. The game object
/// @param playerId. The player id from which the creature gets removed
//
    static void removeTemporaryCreatures(Game& game, int playerId);


//---------------------------------------------------------------------------------------------------------------------
///
/// Moves battle creatures back to field
///
/// @param game. The game object
//
    static void returnCreaturesToField(Game& game);


//---------------------------------------------------------------------------------------------------------------------
///
/// Revives dead creatures with undying trait.
///
/// @param game. The game object
//
    static void reviveUndyingCreatures(Game& game);
};

#endif