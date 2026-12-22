//---------------------------------------------------------------------------------------------------------------------
// Class Card; Is a base class for Creature and Spell;
// Has mana cost, card ID and card name;
//
// Group: Guli Toni
//
// Author: Ivanova Polina, Reisner Lorenz, Zweibrot Alexander
//---------------------------------------------------------------------------------------------------------------------
// 
#ifndef CARD_HPP
#define CARD_HPP

#include <iostream>
#include <string>
#include <map>
#include <vector>


class Card
{
  protected:
    int mana_cost_;
    std::string id_;
    std::string name_;
  
  public:
    
    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Constructor of a Card object; Initializes name, mana cost and ID of a Card;
    //
    // @param int mana cost
    // @param std::string& ID
    // @param std::string& name
    // 
    Card(int mana_cost, const std::string& id, const std::string& name) : mana_cost_(mana_cost), id_(id), name_(name) {}
    

    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Default copy constructor for Card
    //
    // @param Card& reference
    // @return 
    Card(const Card&) = default;
    

    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Default Virtual Card destructor
    //
    // @param
    // @return
    virtual ~Card() = default;
    

    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // virtual method for Creature and Spell
    // prints a single line of one card
    //
    // @param int line number of the line (0 to 3)
    // @return card line string with correct parameters
    virtual std::string printCardLine(int line) const = 0;


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // virtual method for Creature and Spell
    //
    // Getter for type of a card 
    // @param 
    // @return card type as a string
    virtual std::string returnCardType() const = 0;


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Getter for mana cost of a card
    //
    // @param 
    // @return number for mana cost
    int getManaCost() const { return mana_cost_; }


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Getter for ID of a Card
    //
    // @param 
    // @return ID as a string
    std::string getId() const { return id_; }


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Getter for Card's name
    //
    // @param 
    // @return name as a string
    std::string getName() const { return name_; }
};

#endif
