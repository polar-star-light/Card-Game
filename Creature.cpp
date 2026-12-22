//---------------------------------------------------------------------------------------------------------------------
// Class Creature; Derived class from Card class;
// Has attack strength, health, and lists of traits
// 
//
// Group: Guli Toni
//
// Author: Ivanova Polina, Reisner Lorenz, Zweibrot Alexander
//---------------------------------------------------------------------------------------------------------------------
// 
#include "Creature.hpp"
#include "Utils.hpp"
#include "Trait.hpp"
#include "Player.hpp"
#include "Game.hpp"
#include "Gameboard.hpp"


Creature::Creature(int mana_cost, const std::string& id, const std::string& name,
                   int base_attack, int base_health, const std::vector<Trait>& base_traits)
  : Card(mana_cost, id, name), base_attack_(base_attack), current_attack_(base_attack), base_health_(base_health),
    current_health_(base_health), base_traits_(base_traits), current_traits_(base_traits) {}


std::string Creature::printCardLine(int line) const
{
  std::string mana = Utils::leadingZeroNumber(mana_cost_);
  std::string attack = Utils::leadingZeroNumber(current_attack_);
  std::string health = Utils::leadingZeroNumber(current_health_);

  std::string trait_string;
  for (const Trait& trait1 : current_traits_)
  {
    if (trait_string.size() < 5)
    {
      trait_string += trait1.returnTraitID();
    }
  }

  std::sort(trait_string.begin(), trait_string.end());

  while (trait_string.size() < 5)
  {
    trait_string += " ";
  }
  
  switch (line)
  {
  case 0:
    return " _____M" + (mana.size() > 2 ? "**" : mana);

  case 1:
    return "| " + id_ + " |";

  case 2:
    return "| " + trait_string + " |";

  case 3:
    return "A" + (attack.size() > 2 ? "**" : attack) + "___" + "H" + (health.size() > 2 ? "**" : health);
  
  default:
    return "";
  }
}


std::string Creature::getBaseTraitsString() const
{
  if (base_traits_.empty())
  {
    return "-";
  }

  if (base_traits_.size() == 1)
  {
    return base_traits_.front().returnTraitName();
  }

  std::string traits_string;
  for (const Trait& trait : base_traits_)
  {
    if (!traits_string.empty())
    {
      traits_string += ", ";
    }
    traits_string += trait.returnTraitName();
  }
  return traits_string;
}


int Creature::reduceCurrentHealth(int amount)
{
  current_health_ -= amount;
  if (current_health_ < 1)
  {
    current_health_ = 0;
    return 1;
  }
  return 0;
}


bool Creature::checkDead() const
{
  return current_health_ <= 0;
}


void Creature::increaseCurrentHealth(int amount)
{
  current_health_ += amount;
}


void Creature::resetToBaseStats()
{
  current_attack_ = base_attack_;
  current_health_ = base_health_;
  current_traits_ = base_traits_;
}


void Creature::removeTrait(TraitType type)
{
  auto it = std::remove_if(current_traits_.begin(), current_traits_.end(),
  [type](const Trait& trait)
  { return trait.getType() == type; });
  current_traits_.erase(it, current_traits_.end());
}


bool Creature::hasTrait(TraitType type) const
{
  for (const Trait& trait : current_traits_)
  {
    if (trait.getType() == type)
    {
      return true;
    }
  }
  return false;
}


void Creature::addTrait(const Trait& trait)
{
  for (const auto& t : current_traits_)
  {
    if (t.getType() == trait.getType())
      return;
  }
  current_traits_.push_back(trait);
}


void Creature::applyTrait(const Trait& trait)
{
  for (const Trait& current_trait : current_traits_)
  {
    if (current_trait.returnTraitID() == trait.returnTraitID())
    {
      return;
    }
  }
  current_traits_.push_back(trait);
}


void Creature::increaseCurrentAttack(int amount)
{
  current_attack_ += amount;
}


void Creature::removeTraitAlphabetical()
{
  if (current_traits_.empty())
  {
    return;
  }

  auto smallest_alphabetical_trait = current_traits_.begin();
  std::string smallest_trait_id = smallest_alphabetical_trait->returnTraitID();

  for (auto iterator = current_traits_.begin(); iterator != current_traits_.end(); iterator++)
  {
    if (iterator->returnTraitID() < smallest_trait_id)
    {
      smallest_alphabetical_trait = iterator;
      smallest_trait_id = iterator->returnTraitID();
    }
  }
  current_traits_.erase(smallest_alphabetical_trait);
}

