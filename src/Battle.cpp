//---------------------------------------------------------------------------------------------------------------------
//
// Battle.cpp
//
// Group: Guli Toni
//
// Author: Ivanova Polina, Reisner Lorenz, Zweibrot Alexander
//---------------------------------------------------------------------------------------------------------------------
//

#include "Battle.hpp"
#include "Gameboard.hpp"
#include "Player.hpp"
#include "Trait.hpp"
#include <iostream>
#include <algorithm>
#include <memory>

void Battle::runBattlePhase(Game& game)
{
  const ConfigParser& config_parser = game.getConfig();
  std::cout << "\n" << config_parser.getConfig("D_BORDER_BATTLE_PHASE") << std::endl;
  for (int slot_index = 0; slot_index < 7; ++slot_index)
  {
    handleSlot(game, slot_index);
    if (!game.isGameOver() && game.checkWinner())
    {
      game.setGameOver(true);
      return;
    }
  }
  int player_one_id = 1;
  int player_two_id = 2;
  std::cout << config_parser.getConfig("D_BORDER_BATTLE_END") << std::endl;
  removeTemporaryCreatures(game, player_one_id);
  removeTemporaryCreatures(game, player_two_id);
  returnCreaturesToField(game);
  reviveUndyingCreatures(game);
}


void Battle::removeTemporaryCreatures(Game& game, int player_id)
{
  GameBoard& game_board = game.getBoard();
  ConfigParser config_parser = game.getConfig();
  Player& player = game.getPlayerById(player_id);
  for (int slot_index = 1; slot_index < 8; slot_index++)
  {
    std::string battle_slot = "B" + std::to_string(slot_index);
    if (!game_board.isBattleSlotEmpty(player_id, battle_slot))
    {
      std::shared_ptr<Creature> creature = game_board.getCreatureFromBattleSlot(player_id, battle_slot);
      if (creature && creature->getBaseTraitsString().find("Temporary") != std::string::npos)
      {
        std::cout << "[INFO] " << config_parser.getConfig("I_TEMPORARY") << std::endl;
        player.addToGraveyard(creature, game_board);
        game_board.removeCreatureFromBattleSlot(battle_slot, player_id);
      }
    }
  }
  for (int slot_index = 1; slot_index < 8; slot_index++)
  {
    std::string field_slot = "F" + std::to_string(slot_index);
    if (!game_board.isBattleSlotEmpty(player_id, field_slot))
    {
      std::shared_ptr<Creature> creature = game_board.getCreatureFromFieldSlot(player_id, field_slot);
      if (creature && creature->getBaseTraitsString().find("Temporary") != std::string::npos)
      {
        std::string creature_id = creature->getId();
        std::cout << "[INFO] " << config_parser.getConfig("I_TEMPORARY") << std::endl;
        player.addToGraveyard(creature, game_board);
        game_board.removeCreatureFromField(creature_id, player_id);
      }
    }
  }
}


void Battle::handleSlot(Game& game, int slot_index)
{
  std::string slot_id = "B" + std::to_string(slot_index + 1);
  std::cout << "---------------------------------------- SLOT " << (slot_index + 1)
            << " -----------------------------------------" << std::endl;
  GameBoard& game_board = game.getBoard();
  int attacker_id = game.getCurrentAttacker();
  int defender_id = game.getCurrentDefender();
  std::shared_ptr<Creature> attacker_creature = game_board.getCreatureFromBattleSlot(attacker_id, slot_id);
  if (!attacker_creature)
  {
    return;
  }
  std::shared_ptr<Creature> defender_creature = game_board.getCreatureFromBattleSlot(defender_id, slot_id);
  if (!defender_creature)
  {
    handleDirectHit(game, attacker_creature);
  }
  else
  {
    resolveFight(game, attacker_creature, defender_creature, attacker_id, defender_id);
  }
}


void Battle::handleDirectHit(Game& game, std::shared_ptr<Creature> attacker)
{
  const ConfigParser& config_parser = game.getConfig();
  std::cout << "[INFO] " << config_parser.getConfig("I_DIRECT") << std::endl;
  Player& defender = game.getPlayerById(game.getCurrentDefender());
  defender.decreaseHealth(attacker->getCurrentAttack());
}


void Battle::resolveFight(Game& game, std::shared_ptr<Creature> attacker, std::shared_ptr<Creature> defender,
                          int attacker_id, int defender_id)
{
  const ConfigParser& config_parser = game.getConfig();
  std::cout << "[INFO] " << config_parser.getConfig("I_FIGHT") << std::endl;
  bool attacker_first = attacker->hasTrait(TraitType::FIRSTSTRIKE) && !defender->hasTrait(TraitType::FIRSTSTRIKE);
  bool defender_first = defender->hasTrait(TraitType::FIRSTSTRIKE) && !attacker->hasTrait(TraitType::FIRSTSTRIKE);
  if (attacker_first)
  {
    std::cout << config_parser.getConfig("D_ATTACK_1") << std::endl;
    std::cout << "[INFO] " << config_parser.getConfig("I_FIRST_STRIKE") << std::endl;
    executeAttack(game, attacker, defender, attacker_id, defender_id, "");
    if (defender->getCurrentHealth() > 0)
    {
      executeAttack(game, defender, attacker, defender_id, attacker_id, "D_ATTACK_2");
    }
  }
  else if (defender_first)
  {
    std::cout << config_parser.getConfig("D_ATTACK_1") << std::endl;
    std::cout << "[INFO] " << config_parser.getConfig("I_FIRST_STRIKE") << std::endl;
    executeAttack(game, defender, attacker, defender_id, attacker_id, "");
    if (attacker->getCurrentHealth() > 0)
    {
      executeAttack(game, attacker, defender, attacker_id, defender_id, "D_ATTACK_2");
    }
  }
  else
  {
    executeAttack(game, attacker, defender, attacker_id, defender_id, "D_ATTACK_1");
    executeAttack(game, defender, attacker, defender_id, attacker_id, "D_ATTACK_2");
  }

  if (attacker->getCurrentHealth() <= 0)
  {
    game.getPlayerById(attacker_id).addToGraveyard(attacker, game.getBoard());
  }

  if (defender->getCurrentHealth() <= 0)
  {
    game.getPlayerById(defender_id).addToGraveyard(defender, game.getBoard());
  }
}


void Battle::executeAttack(Game& game, std::shared_ptr<Creature> attacker, std::shared_ptr<Creature> defender,
                           int attacker_id, int defender_id, const std::string& label)
{
  const ConfigParser& config_parser = game.getConfig();
  if (!label.empty())
  {
    std::cout << config_parser.getConfig(label) << std::endl;
  }
  int damage = attacker->getCurrentAttack();
  int defender_health_before = defender->getCurrentHealth();
  int was_killed = defender->reduceCurrentHealth(damage);

  if (attacker->hasTrait(TraitType::BRUTAL) && was_killed == 1)
  {
    std::cout << "[INFO] " << config_parser.getConfig("I_BRUTAL") << std::endl;
    int excess_damage = std::max(0, damage - defender_health_before);
    game.getPlayerById(defender_id).decreaseHealth(excess_damage);
  }
  if (attacker->hasTrait(TraitType::LIFESTEAL) && damage > 0)
  {
    std::cout << "[INFO] " << config_parser.getConfig("I_LIFESTEAL") << std::endl;
    attacker->increaseCurrentHealth(2);
  }
  if (attacker->hasTrait(TraitType::VENOMOUS) && damage > 0)
  {
    std::cout << "[INFO] " << config_parser.getConfig("I_VENOMOUS") << std::endl;
    defender->addTrait(Trait(TraitType::POISONED));
  }
  attacker_id = attacker_id / 1;
}


void Battle::returnCreaturesToField(Game& game)
{
  GameBoard& game_board = game.getBoard();
  for (int player_id = 1; player_id <= 2; ++player_id)
  {
    for (int battle_index = 0; battle_index < 7; ++battle_index)
    {
      std::string battle_slot = "B" + std::to_string(battle_index + 1);
      std::shared_ptr<Creature> creature = game_board.getCreatureFromBattleSlot(player_id, battle_slot);
      if (!creature) continue;

      for (int field_index = 0; field_index < 7; ++field_index)
      {
        std::string field_slot = "F" + std::to_string(field_index + 1);
        if (game_board.isSlotEmpty(field_slot, player_id))
        {
          game_board.placeCreature(field_slot, player_id, creature);
          game_board.removeCreatureFromBattleSlot(battle_slot, player_id);
          creature = nullptr;
          break;
        }
      }
      if (creature)
      {
        game.getPlayerById(player_id).addToGraveyard(creature, game_board);
        game_board.removeCreatureFromBattleSlot(battle_slot, player_id);
      }
    }
  }
}


void Battle::reviveUndyingCreatures(Game& game)
{
  const ConfigParser& config_parser = game.getConfig();
  GameBoard& game_board = game.getBoard();
  for (int player_id = 1; player_id <= 2; ++player_id)
  {
    auto& graveyard = game.getPlayerById(player_id).getGraveyard();
    std::vector<std::shared_ptr<Creature>> revived_creatures;
    for (auto it = graveyard.rbegin(); it != graveyard.rend(); ++it)
    {
      std::shared_ptr<Creature> creature = std::dynamic_pointer_cast<Creature>(*it);
      if (creature && creature->hasTrait(TraitType::UNDYING))
      {
        for (int slot_index = 0; slot_index < 7; ++slot_index)
        {
          std::string field_slot = "F" + std::to_string(slot_index + 1);
          if (game_board.isSlotEmpty(field_slot, player_id))
          {
            creature->resetToBaseStats();
            creature->removeTrait(TraitType::UNDYING);
            game_board.placeCreature(field_slot, player_id, creature);
            std::cout << "[INFO] " << config_parser.getConfig("I_UNDYING") << std::endl;
            revived_creatures.push_back(creature);
            break;
          }
        }
      }
    }
    for (auto& creature : revived_creatures)
    {
      auto& gy = game.getPlayerById(player_id).getGraveyard();
      gy.erase(std::remove(gy.begin(), gy.end(), creature), gy.end());
    }
  }
}
