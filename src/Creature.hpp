//---------------------------------------------------------------------------------------------------------------------
// 
// Class Creature; Derived class from Card class;
// Has attack strength, health, and lists of traits
// 
//
// Group: Guli Toni
//
// Author: Ivanova Polina, Reisner Lorenz, Zweibrot Alexander
//---------------------------------------------------------------------------------------------------------------------
// 
#ifndef CREATURE_HPP
#define CREATURE_HPP

#include "Card.hpp"
#include "Trait.hpp"
#include "Utils.hpp"

class Player;
class Game;
class GameBoard;

class Creature : public Card
{
  private:
    int base_attack_;
    int current_attack_;
    int base_health_;
    int current_health_;
    std::vector<Trait> base_traits_;
    std::vector<Trait> current_traits_;
    int round_entered_;

  public:
    
    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Constructor of a Creature Card; Initializes mana cost, name, ID, base health, base attack and base traits;
    //
    // @param int mana cost
    // @param std::string& ID
    // @param std::string name
    // @param int base attack
    // @param int base health
    // @param std::vector<Trait>& list of base traits
    //
    Creature(int mana_cost, const std::string& id, const std::string& name,
         int base_attack, int base_health, const std::vector<Trait>& base_traits);


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Default copy constructor for Creature
    //
    // @param Creature& reference
    // @return 
    Creature(const Creature&) = default;
    
    
    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Default destructor for Creature
    //
    // @param
    // @return name string
    ~Creature() = default;


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // prints a single line of one Creature Card
    //
    // @param int line number of the line (0 to 3)
    // @return card line string with correct parameters
    std::string printCardLine(int line) const override;


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // returns type "Creature" for the card
    //
    // @param
    // @return string "Creature"
    std::string returnCardType() const override { return "Creature"; }


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // getter for base attack private member
    //
    // @param
    // @return integer base attack of a Creature
    int getBaseAttack() const { return base_attack_; }

    
    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // getter for current attack private member
    //
    // @param
    // @return integer current attack of a Creature
    int getCurrentAttack() const { return current_attack_; }


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // getter for base health private member
    //
    // @param
    // @return integer base health of a Creature
    int getBaseHealth() const { return base_health_; }


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // getter for current health private member
    //
    // @param
    // @return integer current health of a Creature
    int getCurrentHealth() const { return current_health_; }


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // getter for base traits private member vector
    //
    // @param
    // @return vector of base traits of a Creature
    std::vector<Trait> getBaseTraits() const { return base_traits_; }


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // creates a string of base traits of a Creature out of a Trait vector
    //
    // @param
    // @return all base traits of a Creature in form of a string separated with comma and whitespace
    std::string getBaseTraitsString() const;


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // reduces health of a Creature by the given amount and checks whether health dropped below 1
    //
    // @param int amount to reduce health by
    // @return 1, if health is below 1 and 0 if health is not below 1
    int reduceCurrentHealth(int amount);


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // increases health of a Creature by the given amount
    //
    // @param int amount to increase Creature's health by 
    // @return 
    void increaseCurrentHealth(int amount);


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // checks whether Creature's health is below 1, if so, Creature is dead
    //
    // @param
    // @return true if dead, false if not dead
    bool checkDead() const;


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // resets attack, health and traits of a Creature to their base values
    //
    // @param
    // @return 
    void resetToBaseStats();

    
    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // adds trait to Creature's current traits
    //
    // @param Trait& trait to add
    // @return 
    void addTrait(const Trait& trait);


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // removes a trait from Creature's current traits
    //
    // @param TraitType trait to remove
    // @return 
    void removeTrait(TraitType type);



    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // checks whether a Creature has a given trait
    //
    // @param TraitType trait to look for
    // @return true, if trait found among Creature's current traits, false, if not
    bool hasTrait(TraitType type) const;


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // add a new given trait to Creature's current traits
    //
    // @param Trait& new trait to add
    // @return 
    void applyTrait(const Trait& trait);


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // increases Creature's current attack by the given amount
    //
    // @param int amount to increase by
    // @return
    void increaseCurrentAttack(int amount);


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // removes the smallest alphabetical trait from Creature's traits
    //
    // @param
    // @return 
    void removeTraitAlphabetical();


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // setter for Creature's current attack 
    //
    // @param int new attack to set 
    // @return 
    void setCurrentAttack(int new_attack) { current_attack_ = new_attack; }


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // setter for Creature's current health 
    //
    // @param int new health to set 
    // @return
    void setCurrentHealth(int new_health) { current_health_ = new_health; }


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // setter for vector of Creature's current traits
    //
    // @param std::vector<Trait>& vector of traits to set
    // @return 
    void setCurrentTraits(const std::vector<Trait>& traits) { current_traits_ = traits; }

    
    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // getter for vector of Creature's current traits
    //
    // @param 
    // @return vector of all current traits
    const std::vector<Trait>& getCurrentTraits() const { return current_traits_; }


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // setter for number of round the Creature entered the gameboard
    //
    // @param int round to set
    // @return 
    void setRoundEntered(int round) { round_entered_ = round; }


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // getter for round the Creature entered the gameboard
    //
    // @param 
    // @return round number
    int getRoundEntered() { return round_entered_; }


};

#endif