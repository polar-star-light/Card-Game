//---------------------------------------------------------------------------------------------------------------------
//
// Gameboard.cpp
//
// Group: Guli Toni
//
// Author: Ivanova Polina, Reisner Lorenz, Zweibrot Alexander
//---------------------------------------------------------------------------------------------------------------------
//

#include "Gameboard.hpp"
#include "Utils.hpp"
#include <iostream>
#include <regex>

void GameBoard::printZone(int player_id, bool is_field) const
{
  for (int line = 0; line < 4; ++line)
  {
    std::cout << (is_field ? "F   " : "B   ");
    for (int slot_index = 0; slot_index < 7; ++slot_index)
    {
      std::shared_ptr<Creature> card_ptr = is_field ? field(player_id, slot_index) : battle(player_id, slot_index);
      if (card_ptr)
      {
        std::cout << card_ptr->printCardLine(line);
      }
      else
      {
        std::cout << "         ";
      }
      std::cout << "   ";
    }
    std::cout << (is_field ? "F" : "B") << std::endl;
  }
}


void GameBoard::printBoard(int current_attacker, int current_defender) const
{
  std::cout << "================================== DEFENDER: PLAYER " << current_defender
            << " ===================================" << std::endl;
  printZone(current_defender, true);
  std::cout << config_.getConfig("D_BORDER_A") << std::endl;
  printZone(current_defender, false);
  std::cout << config_.getConfig("D_BORDER_B") << std::endl;
  printZone(current_attacker, false);
  std::cout << config_.getConfig("D_BORDER_A") << std::endl;
  printZone(current_attacker, true);
  std::cout << "================================== ATTACKER: PLAYER " << current_attacker
            << " ===================================" << std::endl;
}


std::shared_ptr<Creature> GameBoard::field(int player_id, int index) const
{
  std::string slot = "F" + std::to_string(index + 1);
  const auto& zone = (player_id == 1) ? field_zone_player1_ : field_zone_player2_;
  auto it = zone.find(slot);
  return (it != zone.end()) ? it->second : nullptr;
}


std::shared_ptr<Creature> GameBoard::battle(int player_id, int index) const
{
  std::string slot = "B" + std::to_string(index + 1);
  const auto& zone = (player_id == 1) ? battle_zone_player1_ : battle_zone_player2_;
  auto it = zone.find(slot);
  return (it != zone.end()) ? it->second : nullptr;
}


bool GameBoard::isValidSlot(std::string& slot)
{
  std::transform(slot.begin(), slot.end(), slot.begin(), ::toupper);
  std::regex pattern("O?(F|B)[1-7]");
  return std::regex_match(slot, pattern);
}


bool GameBoard::isSlotEmpty(const std::string& slot, int player_id)
{
  const auto& zone = (player_id == 1) ? field_zone_player1_ : field_zone_player2_;
  return zone.find(slot) == zone.end() || zone.at(slot) == nullptr;
}


void GameBoard::placeCreature(const std::string& slot, int player_id, std::shared_ptr<Creature> creature)
{
  auto& zone = (player_id == 1) ? field_zone_player1_ : field_zone_player2_;
  zone[slot] = creature;
}


std::shared_ptr<Creature> GameBoard::getCreatureFromFieldSlot(int player_id, const std::string& slot) const
{
  const auto& zone = (player_id == 1) ? field_zone_player1_ : field_zone_player2_;
  return zone.at(slot);
}


std::shared_ptr<Creature> GameBoard::getCreatureFromBattleSlot(int player_id, const std::string& slot) const
{
  const auto& zone = (player_id == 1) ? battle_zone_player1_ : battle_zone_player2_;
  auto it = zone.find(slot);
  return (it != zone.end()) ? it->second : nullptr;
}


bool GameBoard::isBattleSlotEmpty(int player_id, const std::string& slot) const
{
  const auto& zone = (player_id == 1) ? battle_zone_player1_ : battle_zone_player2_;
  auto it = zone.find(slot);
  return it == zone.end() || it->second == nullptr;
}


void GameBoard::moveCreatureToBattleZone(int player_id, const std::string& field_slot, const std::string& battle_slot)
{
  auto& battle_zone = (player_id == 1) ? battle_zone_player1_ : battle_zone_player2_;
  auto& field_zone = (player_id == 1) ? field_zone_player1_ : field_zone_player2_;
  battle_zone[battle_slot] = field_zone[field_slot];
  field_zone[field_slot] = nullptr;
}


void GameBoard::removeCreatureFromField(const std::string& creature_id, int player_id)
{
  auto& field_zone = (player_id == 1) ? field_zone_player1_ : field_zone_player2_;
  for (auto it = field_zone.begin(); it != field_zone.end(); ++it)
  {
    if (it->second && it->second->getId() == creature_id)
    {
      field_zone.erase(it);
      return;
    }
  }
}


void GameBoard::removeCreature(std::shared_ptr<Card> card, int player_id)
{
  auto& battle_zone = (player_id == 1) ? battle_zone_player1_ : battle_zone_player2_;
  auto& field_zone = (player_id == 1) ? field_zone_player1_ : field_zone_player2_;
  for (auto it = battle_zone.begin(); it != battle_zone.end(); ++it)
  {
    if (it->second == card)
    {
      battle_zone.erase(it);
      return;
    }
  }
  for (auto it = field_zone.begin(); it != field_zone.end(); ++it)
  {
    if (it->second == card)
    {
      field_zone.erase(it);
      return;
    }
  }
}


void GameBoard::removeCreatureFromBattleSlot(const std::string& slot, int player_id)
{
  auto& zone = (player_id == 1) ? battle_zone_player1_ : battle_zone_player2_;
  zone.erase(slot);
}


void GameBoard::removeCreatureFromFieldSlot(const std::string& slot, int player_id)
{
  auto& zone = (player_id == 1) ? field_zone_player1_ : field_zone_player2_;
  zone.erase(slot);
}


std::vector<std::shared_ptr<Creature>> GameBoard::getCreatures(int player_id) const
{
  std::vector<std::shared_ptr<Creature>> creatures;
  const auto& battle_zone = (player_id == 1) ? battle_zone_player1_ : battle_zone_player2_;
  const auto& field_zone = (player_id == 1) ? field_zone_player1_ : field_zone_player2_;
  for (const auto& pair : battle_zone)
  {
    creatures.push_back(pair.second);
  }
  for (const auto& pair : field_zone)
  {
    creatures.push_back(pair.second);
  }
  return creatures;
}


void GameBoard::cloneCreature(int player_id, std::shared_ptr<Creature> creature)
{
  auto& field_zone = (player_id == 1) ? field_zone_player1_ : field_zone_player2_;
  for (auto& [slot_key, slot_value] : field_zone)
  {
    if (!slot_value)
    {
      auto cloned_creature = std::make_shared<Creature>(*creature);
      cloned_creature->setCurrentAttack(creature->getCurrentAttack());
      cloned_creature->setCurrentHealth(creature->getCurrentHealth());
      cloned_creature->setCurrentTraits(creature->getCurrentTraits());
      cloned_creature->applyTrait(Trait(TraitType::HASTE));
      cloned_creature->applyTrait(Trait(TraitType::TEMPORARY));
      slot_value = cloned_creature;
      return;
    }
  }
}


bool GameBoard::placeRevivedCreature(int player_id, std::shared_ptr<Creature> creature)
{
  auto& field_zone = (player_id == 1) ? field_zone_player1_ : field_zone_player2_;
  for (auto& [slot_key, slot_value] : field_zone)
  {
    if (!slot_value)
    {
      slot_value = creature;
      return true;
    }
  }
  return false;
}


std::map<std::string, std::shared_ptr<Creature>> GameBoard::getBattleZone(int player_id) const
{
  return (player_id == 1) ? battle_zone_player1_ : battle_zone_player2_;
}


std::map<std::string, std::shared_ptr<Creature>> GameBoard::getFieldZone(int player_id) const
{
  return (player_id == 1) ? field_zone_player1_ : field_zone_player2_;
}
