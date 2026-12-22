//---------------------------------------------------------------------------------------------------------------------
//
// Class Player
// 
// Manages card hand, deck, gameboard
//
// Group: Guli Toni
//
// Author: Ivanova Polina, Reisner Lorenz, Zweibrot Alexander
//---------------------------------------------------------------------------------------------------------------------
// 
#include "Player.hpp"
#include "Error.hpp"
#include "Gameboard.hpp"
#include "Game.hpp"

Player::Player(std::string name, int player_id, int health, int mana, 
               std::vector<std::shared_ptr<Card>>& deck,
               std::vector<std::shared_ptr<Card>>& hand,
               std::vector<std::shared_ptr<Card>>& graveyard)
  : name_(name), player_id_(player_id), health_(health), mana_(mana), deck_(deck), hand_(hand), graveyard_(graveyard) {}

std::string Player::getName() const
{
  return name_;
}

int Player::getHealth() const
{
  return health_;
}

int Player::getMana() const
{
  return mana_;
}

int Player::getDeckSize() const
{
  return static_cast<int>(deck_.size());
}

int Player::getGraveyardSize() const
{
  return static_cast<int>(graveyard_.size());
}

void Player::setHealth(int new_health)
{
  health_ = new_health;
}

void Player::setMana(int new_mana)
{
  mana_ = new_mana;
}

void Player::decreaseHealth(int amount)
{
  health_ -= amount;
  if (health_ < 0)
  {
    health_ = 0;
  }
}

void Player::increaseMana(int amount)
{
  mana_ += amount;
}

void Player::decreaseMana(int amount){
  mana_ -= amount;
  if (mana_ < 0)
  {
    mana_ = 0;
  }
}

std::vector<std::shared_ptr<Card>>& Player::getDeck()
{
  return deck_;
}

std::vector<std::shared_ptr<Card>>& Player::getHand()
{
  return hand_;
}

std::vector<std::shared_ptr<Card>>& Player::getGraveyard()
{
  return graveyard_;
}


void Player::printCards(const std::vector<std::shared_ptr<Card>>& cards) const
{
  if (cards.empty())
  {
    return;
  }

  const int total_lines = 4;
  const int max_cards_per_row = 7;

  size_t total_cards = cards.size();
  size_t current_card = 0;

  while (current_card < total_cards)
  {
    for (int line = 0; line < total_lines; line++)
    {
      std::cout << " ";
      for (size_t i = 0; i < max_cards_per_row && current_card + i < total_cards; i++)
      {
        std::cout << "   " << cards[current_card + i]->printCardLine(line);
      }
      std::cout << std::endl;
    }
    current_card += max_cards_per_row;
  }
}


void Player::drawCard()
{
  std::shared_ptr<Card> drawn_card;

  if (!deck_.empty())
  {
    drawn_card = deck_.front();
    hand_.push_back(drawn_card);
    deck_.erase(deck_.begin());
  }
  else
  {
    int player_id_won;
    if (player_id_ == 1)
    {
      player_id_won = 2;
    }
    else
    {
      player_id_won = 1;
    }
    std::cout << std::endl;
    std::cout << "======================================= GAME END ========================================\n";
    std::cout << "No more cards to draw." << std::endl;
    std::cout << "Player " << player_id_won << " has won! Congratulations!\n";
    std::cout << "=========================================================================================\n";
    Error::throwError(Error::TerminatingError::SUCCESS, "");
  }
  

}


void Player::redrawCards(const ConfigParser& config_parser)
{

  if (hand_.size() < 2)
  {
    Error::throwError(Error::CommandError::E_REDRAW_NOT_ENOUGH_CARDS, config_parser);
  }
  
  int new_hand_size = hand_.size() - 1;
  for (auto& card : hand_)
  {
    deck_.push_back(card);
  }
  hand_.clear();

  for (int i = 0; i < new_hand_size; i++)
  {
    drawCard();
  }
  
}


bool Player::hasCardInHand(const std::string& card_id) const
{
  for (const auto& card : hand_)
  {
    if (card->getId() == card_id)
    {
      return true;
    }
  }
  return false;
}


std::shared_ptr<Card> Player::getCardFromHand(const std::string& card_id) const
{
  for (const auto& card : hand_)
  {
    if (card->getId() == card_id)
    {
      return card;
    }
  }
 return nullptr;
}


void Player::removeCardFromHand(const std::string& card_id)
{
  for (auto it = hand_.begin(); it != hand_.end(); ++it)
  {
    if ((*it)->getId() == card_id)
    {
      hand_.erase(it);
      return;
    }
  }
}


int Player::getPlayerId() const
{
  return player_id_;
}


void Player::addToGraveyard(std::shared_ptr<Card> card, GameBoard& game_board)
{
  graveyard_.push_back(card);
  game_board.removeCreature(card, player_id_);
}


bool Player::findCardInGraveyard(const std::string& card_id) const
{
  for (const auto& card : graveyard_)
  {
    if (card->getId() == card_id)
    {
      return true;
    }
  }
  return false;

}


void Player::printGraveyard() const
{
  if (graveyard_.empty())
  {
    return;
  }
  
  for (auto iterator = graveyard_.end() - 1; iterator >= graveyard_.begin(); iterator--)
  {
    std::cout << (*iterator)->getId() << " | " << (*iterator)->getName() << std::endl;
  }
}


std::shared_ptr<Creature> Player::getCreatureFromGraveyard(const std::string& target)
{
  for (auto current_creature = graveyard_.begin(); current_creature != graveyard_.end(); current_creature++)
  {
    if ((*current_creature)->getId() == target)
    {
      std::shared_ptr<Creature> creature = std::dynamic_pointer_cast<Creature>(*current_creature);
      graveyard_.erase(current_creature);
      return creature;
    }
  }
  return nullptr;
}


void Player::addCreatureToHand(std::shared_ptr<Creature> creature)
{
  hand_.push_back(creature);
}