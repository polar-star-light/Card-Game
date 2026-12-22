//---------------------------------------------------------------------------------------------------------------------
//
// Class Trait;
// Stores Trait Types 
//
// Group: Guli Toni
//
// Author: Ivanova Polina, Reisner Lorenz, Zweibrot Alexander
//---------------------------------------------------------------------------------------------------------------------
// 
#include "Trait.hpp"



std::string Trait::returnTraitID() const
{
  switch (type_)
  {
  case TraitType::BRUTAL:
    return "B";
  case TraitType::CHALLENGER:
    return "C";
  case TraitType::FIRSTSTRIKE:
    return "F";
  case TraitType::HASTE:
    return "H";
  case TraitType::LIFESTEAL:
    return "L";
  case TraitType::POISONED:
    return "P";
  case TraitType::REGENERATE:
    return "R";
  case TraitType::TEMPORARY:
    return "T";
  case TraitType::UNDYING:
    return "U";
  case TraitType::VENOMOUS:
    return "V";
  default:
    return "";
  }
}

std::string Trait::returnTraitName() const
{
  switch (type_)
  {
  case TraitType::BRUTAL:
    return "Brutal";
  case TraitType::CHALLENGER:
    return "Challenger";
  case TraitType::FIRSTSTRIKE:
    return "First Strike";
  case TraitType::HASTE:
    return "Haste";
  case TraitType::LIFESTEAL:
    return "Lifesteal";
  case TraitType::POISONED:
    return "Poisoned";
  case TraitType::REGENERATE:
    return "Regenerate";
  case TraitType::TEMPORARY:
    return "Temporary";
  case TraitType::UNDYING:
    return "Undying";
  case TraitType::VENOMOUS:
    return "Venomous";
  default:
    return "";
  }
}