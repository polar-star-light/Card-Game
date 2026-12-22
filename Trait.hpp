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
#ifndef TRAIT_HPP
#define TRAIT_HPP

#include <iostream>
#include <string>


enum class TraitType
{
  BRUTAL,
  CHALLENGER,
  FIRSTSTRIKE,
  HASTE,
  LIFESTEAL,
  POISONED,
  REGENERATE,
  TEMPORARY,
  UNDYING,
  VENOMOUS
};

class Trait
{
  private:
    TraitType type_;
  
  public:
    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Trait constructor; Assignes type_ private member
    //
    // @param TraitType type of the trait
    // @return 
    Trait(TraitType type) : type_(type) {}
    

    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Trait default copy constructor;
    //
    // @param Trait reference
    // @return 
    Trait(const Trait&) = default;


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Trait default destructor;
    //
    // @param 
    // @return 
    ~Trait() = default;


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Returns trait ID based on trait type_
    //
    // @param
    // @return trait ID as a string
    std::string returnTraitID() const;


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Returns trait name based on trait type_
    //
    // @param
    // @return trait name as a string
    std::string returnTraitName() const;

    
    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Getter for type_ of Trait
    //
    // @param
    // @return type_ 
    TraitType getType() const { return type_; }
};


#endif