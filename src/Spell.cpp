//--------------------------------------------------------------------------------------------------------------------- 
// 
// Spell.cpp
// 
// Group: Guli Toni 
// 
// Author: Ivanova Polina, Reisner Lorenz, Zweibrot Alexander 
//--------------------------------------------------------------------------------------------------------------------- 
// 

#include "Spell.hpp"
#include "Game.hpp"
#include "Trait.hpp"

std::string Spell::printCardLine(int line) const
{
  std::string mana = Utils::leadingZeroNumber(mana_cost_);
  if (mana_cost_ < 0)
  {
    mana = "XX";
  }
  
  switch (line)
  {
  case 0:
    return " _____M" + mana;

  case 1:
    return "| " + id_ + " |";

  case 2:
    return "|       |";

  case 3:
    return " _______ ";
  
  default:
    return "";
  }
}


void Spell::setManaCost(int new_mana_cost)
{
  mana_cost_ = new_mana_cost; 
}


void Spell::applyGeneralSpell(Game& game, int player_id)
{
  GameBoard& board = game.getBoard();
  Player& player = game.getPlayerById(player_id);
  int opponend_id = (player_id == 1) ? 2 : 1;
  Player& opponent = game.getPlayerById(opponend_id);

  if (id_ == "BTLCY")
  {
    std::vector<std::shared_ptr<Creature>> creatures = board.getCreatures(player_id);
    for (auto& creature : creatures)
    {
      creature->increaseCurrentAttack(3);
      creature->applyTrait(Trait(TraitType::HASTE));
      creature->applyTrait(Trait(TraitType::TEMPORARY));

    }
  }

  else if (id_ == "METOR")
  {
    std::vector<std::shared_ptr<Creature>> opponent_creatures = board.getCreatures(opponend_id);
    for (auto& creature: opponent_creatures)
    {
      if (creature == nullptr)
        continue;
      if (creature->reduceCurrentHealth(3))
      {
        opponent.addToGraveyard(creature, board);
      }
    }

    std::vector<std::shared_ptr<Creature>> creatures = board.getCreatures(player_id);
    for (auto& creature: creatures)
    {
      if (creature == nullptr)
        continue;
      if (creature->reduceCurrentHealth(3))
      {
        player.addToGraveyard(creature, board);
      }
    }
  }

  else if (id_ == "FIRBL")
  {

    std::vector<std::shared_ptr<Creature>> creatures = board.getCreatures(opponend_id);
    for (auto& creature: creatures)
    { 
      if (creature == nullptr)
        continue;
      if (creature->reduceCurrentHealth(2))
      {
        opponent.addToGraveyard(creature, board);
      }
    }
  }

  player.decreaseMana(this->getManaCost());
  player.removeCardFromHand(this->getId());
}


void Spell::applyTargetSpell(Game& game, int player_id, const std::string& target, int command_player)
{
  std::shared_ptr<Creature> target_creature;
  Player& target_player = game.getPlayerById(player_id);
  Player& player = game.getPlayerById(command_player);

  if(target[0] == 'F')
  {
    target_creature = game.getBoard().getCreatureFromFieldSlot(player_id, target);
  }
  else
  {
    target_creature = game.getBoard().getCreatureFromBattleSlot(player_id, target);
  }

  if (id_ == "CLONE")
  {
    game.getBoard().cloneCreature(player_id, target_creature);
    this->setManaCost((target_creature->getManaCost() + 1) / 2);
  }
  else if (id_ == "CURSE")
  {
    target_creature->applyTrait(Trait(TraitType::TEMPORARY));
    this->setManaCost(target_creature->getManaCost() + 1);
  }
  else if (id_ == "SHOCK")
  {
    if (target_creature->reduceCurrentHealth(1))
    {
      target_player.addToGraveyard(target_creature, game.getBoard());
    }
  }
  else if (id_ == "MOBLZ")
  {
    target_creature->applyTrait(Trait(TraitType::HASTE));
    target_creature->increaseCurrentAttack(1);
  }
  else if (id_ == "RRUSH")
  {
    target_creature->applyTrait(Trait(TraitType::FIRSTSTRIKE));
    target_creature->applyTrait(Trait(TraitType::TEMPORARY));
    target_creature->increaseCurrentAttack(2);
  }
  else if (id_ == "SHILD")
  {
    target_creature->increaseCurrentHealth(2);
  }
  else if (id_ == "AMPUT")
  {
    target_creature->removeTraitAlphabetical();
  }
  else if (id_ == "FINAL")
  {
    target_creature->applyTrait(Trait(TraitType::BRUTAL));
    target_creature->applyTrait(Trait(TraitType::HASTE));
    target_creature->applyTrait(Trait(TraitType::TEMPORARY));
    target_creature->increaseCurrentAttack(3);
  }
  else if (id_ == "LYLTY")
  {
    target_creature->applyTrait(Trait(TraitType::HASTE));
    target_creature->increaseCurrentHealth(1);
  }
  else if (id_ == "ZMBFY")
  {
    target_creature->applyTrait(Trait(TraitType::VENOMOUS));
    target_creature->applyTrait(Trait(TraitType::UNDYING));
  }
  else if (id_ == "BLOOD")
  {
    target_creature->applyTrait(Trait(TraitType::BRUTAL));
    target_creature->applyTrait(Trait(TraitType::LIFESTEAL));
    target_creature->reduceCurrentHealth((target_creature->getCurrentHealth()) / 2);
  }

  player.decreaseMana(this->getManaCost());
  player.removeCardFromHand(this->getId());
}


void Spell::applyGraveyardSpell(Game& game, int player_id, const std::string& target)
{
  Player& player = game.getPlayerById(player_id);
  std::shared_ptr<Creature> target_creature;
  target_creature = player.getCreatureFromGraveyard(target);

  if (id_ == "MEMRY")
  {
    if (game.getBoard().placeRevivedCreature(player_id, target_creature))
    {
      target_creature->setCurrentHealth(target_creature->getBaseHealth());
      target_creature->setCurrentTraits(target_creature->getBaseTraits());
      target_creature->applyTrait(Trait(TraitType::HASTE));
      target_creature->applyTrait(Trait(TraitType::TEMPORARY));
    }
    this->setManaCost((target_creature->getManaCost() + 1) / 2);
  }
  
  else if (id_ == "REVIV")
  {
    target_creature->setCurrentHealth(target_creature->getBaseHealth());
    target_creature->setCurrentTraits(target_creature->getBaseTraits());
    player.addCreatureToHand(target_creature);
  }

  player.decreaseMana(this->getManaCost());
  player.removeCardFromHand(this->getId());
}
