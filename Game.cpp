//---------------------------------------------------------------------------------------------------------------------
//
// Class Game;
// Central class of the program;
// Contains the most functions needed for the game process;
//
// Group: Guli Toni
//
// Author: Ivanova Polina, Reisner Lorenz, Zweibrot Alexander
//---------------------------------------------------------------------------------------------------------------------
// 
#include "Game.hpp"
#include "Creature.hpp"
#include "Error.hpp"
#include "Player.hpp"
#include "Battle.hpp"
#include <iostream>
#include <fstream>


Game::Game(const std::string& gameConfigPath, const std::string& messageConfigPath)
: config_(), board_(config_), all_creatures_(initializeAllCreature()), 
  all_spells_(initializeAllSpellCards())
  {
  config_.loadGameConfig(gameConfigPath);
  config_.loadMessageConfig(messageConfigPath);
  game_config_path_ = gameConfigPath;
  
  int health = std::stoi(config_.getConfig("PLAYER_HEALTH"));
  max_rounds_ = std::stoi(config_.getConfig("MAX_ROUNDS"));
  mana_pool_size_ = std::stoi(config_.getConfig("MANA_POOL_SIZE"));
  round_counter_ = 0;
  current_attacker_ = 1;
  current_defender_ = 2;

  std::vector<std::shared_ptr<Card>> deck1 = createCards(config_.getConfig("PLAYER_1_DECK"));
  std::vector<std::shared_ptr<Card>> deck2 = createCards(config_.getConfig("PLAYER_2_DECK"));
  std::vector<std::shared_ptr<Card>> empty_hand1;
  std::vector<std::shared_ptr<Card>> empty_graveyard1;
  std::vector<std::shared_ptr<Card>> empty_hand2;
  std::vector<std::shared_ptr<Card>> empty_graveyard2;

  this->player1_ = std::make_unique<Player>("Player 1", 1, health, mana_pool_size_, deck1, empty_hand1, empty_graveyard1);
  this->player2_ = std::make_unique<Player>("Player 2", 2, health, mana_pool_size_, deck2, empty_hand2, empty_graveyard2);
  game_over_ = false;
}


void Game::start()
{
  std::cout << config_.getConfig("D_BORDER_D") << std::endl;
  std::cout << config_.getConfig("D_WELCOME") << std::endl;
  std::cout << config_.getConfig("D_BORDER_D") << std::endl;

  for (int i = 0; i < 6; i++)
  {
    player1_->drawCard();
  }

  for (int i = 0; i < 6; i++)
  {
    player2_->drawCard();
  }
  
  nextRound();
}


void Game::nextRound()
{
  while (!game_over_ && !checkWinner())
  {
    prepareRound();
    playPhase(current_attacker_);
    playPhase(current_defender_);
    Battle::runBattlePhase(*this);
    if (round_counter_ % 2 == 1)
    {
      std::swap(current_attacker_, current_defender_);
    }
  }
  
  std::ofstream file(game_config_path_, std::ios::app);
  if (file.is_open())
  {
    if (winner_id_ == 0)
    {
      file << "\n" << config_.getConfig("D_TIE") << "\n";
    }
    else
    {
      file << "\nPlayer " << winner_id_ << " has won! Congratulations!\n";
    }
    file.close();
  }
  else
  {
    Error::throwError(Error::TerminatingError::INVALID_FILE, game_config_path_);
  }
}


void Game::prepareRound()
{
  round_counter_++;
  std::cout << std::endl;
  std::cout << config_.getConfig("D_BORDER_D") << std::endl;
  std::cout << "                                         ROUND " << round_counter_ << std::endl;
  std::cout << config_.getConfig("D_BORDER_D") << std::endl;

  if (isBoardPrintingEnabled())
  {
    board_.printBoard(current_attacker_, current_defender_);
  }

  if (current_attacker_ == 1)
  {
    player1_->drawCard();
    player2_->drawCard();
  }
  else
  {
    player2_->drawCard();
    player1_->drawCard();
  }

  adjustMana(*this);
}


void Game::playPhase(int player_id)
{
  bool player_finished = false;

  while (!player_finished)
  {
    try
    {
      Command command;
      if (command.getCommand(player_id, config_))
      {
        command.execute(*this, player_id);
      }

      if (command.getCommandType() == CommandType::DONE)
      {
        player_finished = true;
      }
    }
    catch (Error::CommandError&)
    {
      player_finished = false;
    }
  }
}


void Game::adjustMana(Game& game)
{
  if (game.round_counter_ % 2 == 1)
  {
    game.mana_pool_size_++;
    game.player1_->setMana(game.mana_pool_size_);
    game.player2_->setMana(game.mana_pool_size_);
  }
}


std::map<std::string, Creature> Game::initializeAllCreature()
{
 std::map<std::string, Creature> creatures;

  creatures.emplace(std::string("agrat"), 
    Creature(1, "AGRAT", "Angry Rat", 1, 1, {Trait(TraitType::HASTE)}));
  creatures.emplace(std::string("cadet"), 
    Creature(1, "CADET", "Cadet", 2, 1, {}));
  creatures.emplace(std::string("farmr"), 
    Creature(1, "FARMR", "Farmer", 1, 2, {Trait(TraitType::HASTE)}));
  creatures.emplace(std::string("sqirl"), 
    Creature(1, "SQIRL", "Squirrel Soldier", 1, 1, {Trait(TraitType::FIRSTSTRIKE)}));
  creatures.emplace(std::string("fshld"), 
    Creature(2, "FSHLD", "Floating Shield", 0, 8, {}));
  creatures.emplace(std::string("nitmr"), 
    Creature(2, "NITMR", "Nightmare", 5, 1, {Trait(TraitType::HASTE), Trait(TraitType::TEMPORARY)}));
  creatures.emplace(std::string("soldr"), 
    Creature(2, "SOLDR", "Soldier", 3, 4, {}));
  creatures.emplace(std::string("snake"), 
    Creature(2, "SNAKE", "Snake", 2, 1, {Trait(TraitType::VENOMOUS)}));
  creatures.emplace(std::string("hwolf"), 
    Creature(2, "HWOLF", "Hungry Wolf", 3, 2, {Trait(TraitType::BRUTAL)}));
  creatures.emplace(std::string("zombi"), 
    Creature(2, "ZOMBI", "Zombie", 2, 2, {Trait(TraitType::UNDYING)}));
  creatures.emplace(std::string("asasn"), 
    Creature(3, "ASASN", "Assassin", 5, 2, {Trait(TraitType::FIRSTSTRIKE)}));
  creatures.emplace(std::string("cvlry"), 
    Creature(3, "CVLRY", "Cavalry", 4, 4, {Trait(TraitType::HASTE)}));
  creatures.emplace(std::string("gldtr"), 
    Creature(3, "GLDTR", "Gladiator", 5, 3, {Trait(TraitType::CHALLENGER)}));
  creatures.emplace(std::string("knght"), 
    Creature(3, "KNGHT", "Knight", 4, 6, {Trait(TraitType::HASTE)}));
  creatures.emplace(std::string("vamps"), 
    Creature(3, "VAMPS", "Vampire Soldier", 4, 3, {Trait(TraitType::LIFESTEAL)}));
  creatures.emplace(std::string("alchm"), 
    Creature(4, "ALCHM", "Alchemist", 4, 6, {Trait(TraitType::VENOMOUS)}));
  creatures.emplace(std::string("tutor"), 
    Creature(4, "TUTOR", "Evil Tutor", 5, 4, {Trait(TraitType::CHALLENGER), Trait(TraitType::LIFESTEAL)}));
  creatures.emplace(std::string("turtl"), 
    Creature(4, "TURTL", "Giant Turtle", 3, 11, {}));
  creatures.emplace(std::string("ninja"), 
    Creature(4, "NINJA", "Ninja", 6, 4, {Trait(TraitType::FIRSTSTRIKE), Trait(TraitType::HASTE)}));
  creatures.emplace(std::string("guard"), 
    Creature(5, "GUARD", "Eternal Guardian", 5, 5, {Trait(TraitType::HASTE), Trait(TraitType::UNDYING)}));
  creatures.emplace(std::string("raptr"), 
    Creature(5, "RAPTR", "Raptor", 7, 4, {Trait(TraitType::BRUTAL), Trait(TraitType::FIRSTSTRIKE)}));
  creatures.emplace(std::string("wrlck"), 
    Creature(5, "WRLCK", "Warlock", 4, 7, {Trait(TraitType::LIFESTEAL), Trait(TraitType::VENOMOUS)}));
  creatures.emplace(std::string("golem"), 
    Creature(6, "GOLEM", "Golem", 5, 12, {Trait(TraitType::REGENERATE)}));
  creatures.emplace(std::string("hydra"), 
    Creature(6, "HYDRA", "Hydra", 7, 6, {Trait(TraitType::REGENERATE), Trait(TraitType::UNDYING)}));
  creatures.emplace(std::string("kingv"), 
    Creature(6, "KINGV", "King V", 6, 11, {Trait(TraitType::CHALLENGER), Trait(TraitType::HASTE)}));
  creatures.emplace(std::string("llich"), 
    Creature(7, "LLICH", "Likeable Lich", 9, 6, {Trait(TraitType::LIFESTEAL), Trait(TraitType::UNDYING)}));
  creatures.emplace(std::string("t_rex"), 
    Creature(7, "T_REX", "T-Rex", 13, 9, {Trait(TraitType::BRUTAL)}));
  creatures.emplace(std::string("vampl"), 
    Creature(7, "VAMPL", "Vampire Lord", 10, 7, {Trait(TraitType::CHALLENGER), Trait(TraitType::LIFESTEAL)}));
  creatures.emplace(std::string("angel"), 
    Creature(8, "ANGEL", "Angel", 9, 14, {Trait(TraitType::HASTE)}));
  creatures.emplace(std::string("dragn"), 
    Creature(8, "DRAGN", "Dragon", 13, 10, {Trait(TraitType::BRUTAL), Trait(TraitType::CHALLENGER)}));
  creatures.emplace(std::string("slayr"), 
    Creature(8, "SLAYR", "Slayer", 15, 6, {Trait(TraitType::FIRSTSTRIKE), Trait(TraitType::HASTE)}));
  creatures.emplace(std::string("d_god"), 
    Creature(9, "D_GOD", "Demi-God", 15, 15, {Trait(TraitType::REGENERATE), Trait(TraitType::UNDYING)}));
  creatures.emplace(std::string("devil"), 
    Creature(9, "DEVIL", "Devil", 16, 7, {Trait(TraitType::BRUTAL), Trait(TraitType::FIRSTSTRIKE)}));

  return creatures;
}

std::map<std::string, Spell> Game::initializeAllSpellCards()
{
  std::map<std::string, Spell> spells;

  spells.emplace(std::string("btlcy"), Spell(3, "BTLCY", "Battle Cry", SpellType::GENERAL));
  spells.emplace(std::string("metor"), Spell(4, "METOR", "Meteor", SpellType::GENERAL));
  spells.emplace(std::string("firbl"), Spell(5, "FIRBL", "Fireball", SpellType::GENERAL));
  spells.emplace(std::string("clone"), Spell(-1, "CLONE", "Clone", SpellType::TARGET));
  spells.emplace(std::string("curse"), Spell(-1, "CURSE", "Death Curse", SpellType::TARGET));
  spells.emplace(std::string("shock"), Spell(1, "SHOCK", "Shock", SpellType::TARGET));
  spells.emplace(std::string("moblz"), Spell(2, "MOBLZ", "Mobilize", SpellType::TARGET));
  spells.emplace(std::string("rrush"), Spell(2, "RRUSH", "Rapid Rush", SpellType::TARGET));
  spells.emplace(std::string("shild"), Spell(2, "SHILD", "Shield", SpellType::TARGET));
  spells.emplace(std::string("amput"), Spell(3, "AMPUT", "Amputate", SpellType::TARGET));
  spells.emplace(std::string("final"), Spell(3, "FINAL", "Final Act", SpellType::TARGET));
  spells.emplace(std::string("lylty"), Spell(3, "LYLTY", "Loyalty", SpellType::TARGET));
  spells.emplace(std::string("zmbfy"), Spell(4, "ZMBFY", "Zombify", SpellType::TARGET));
  spells.emplace(std::string("blood"), Spell(5, "BLOOD", "Bloodlust", SpellType::TARGET));
  spells.emplace(std::string("memry"), Spell(-1, "MEMRY", "Heroic Memory", SpellType::GRAVEYARD));
  spells.emplace(std::string("reviv"), Spell(2, "REVIV", "Revive", SpellType::GRAVEYARD));

  return spells;
}


const Creature& Game::getCreature(const std::string& name) const
{
  auto it = all_creatures_.find(name);
  if (it != all_creatures_.end())
  {
    return it->second;
  }
  throw Error::CommandError::E_DEFAULT;
}


const Spell& Game::getSpell(const std::string& name) const
{
  auto it = all_spells_.find(name);
  if (it != all_spells_.end())
  {
    return it->second;
  }
  Error::throwError(Error::CommandError::E_INVALID_CARD, config_);
  return all_spells_.begin()->second;
}


std::vector<std::shared_ptr<Card>> Game::createCards(const std::string& card_strings)
{
  std::vector<std::shared_ptr<Card>> vector_of_cards;
  
  std::vector<std::string> card_ids_strings = Utils::splitStringSemicolon(card_strings);
  for (auto& string : card_ids_strings)
  {
    std::transform(string.begin(), string.end(), string.begin(), ::tolower);
  }


  for (auto& string : card_ids_strings)
  {
    auto creatures_iterator = all_creatures_.find(string);
    if (creatures_iterator != all_creatures_.end())
    {
      std::shared_ptr<Card> new_card = std::make_shared<Creature>(creatures_iterator->second);
      vector_of_cards.push_back(new_card);
    }

    else
    {
      auto spells_iterator = all_spells_.find(string);
      if (spells_iterator != all_spells_.end())
      {
        std::shared_ptr<Card> new_card = std::make_shared<Spell>(spells_iterator->second);
        vector_of_cards.push_back(new_card);
      }
    }
  }

  return vector_of_cards;
}


Player& Game::getPlayerById(int id)
{
  if (id == 1)
  {
    return getPlayer1();
  }
  else
  {
    return getPlayer2();
  }
}


bool Game::isBoardPrintingEnabled() const
{
  return board_printing_enabled_;
}


void Game::toggleBoardPrinting()
{
  board_printing_enabled_ = !board_printing_enabled_;
}


GameBoard& Game::getBoard()
{
  return board_;
}


int Game::getCurrentPlayerId() const
{
  if (round_counter_ == 1 || ((round_counter_) / 2) % 2 == 0)
  {
    return 1;
  }
  else
  {
    return 2;
  }
}


bool Game::isCardIdValid(const std::string& id) const
{
  return all_creatures_.count(id) > 0 || all_spells_.count(id) > 0;
}


bool Game::checkWinner()
{
  if (player1_->getHealth() <= 0 && player2_->getHealth() <= 0)
  {
    std::cout << "\n" << config_.getConfig("D_BORDER_GAME_END") << std::endl;
    std::cout << config_.getConfig("D_END_PLAYER_DEFEATED") << std::endl;
    std::cout << config_.getConfig("D_TIE") << std::endl;
    std::cout << config_.getConfig("D_BORDER_D") << std::endl;
    winner_id_ = 0;
    return true;
  }
  else if (player1_->getHealth() <= 0)
  {
    std::cout << "\n" << config_.getConfig("D_BORDER_GAME_END") << std::endl;
    std::cout << config_.getConfig("D_END_PLAYER_DEFEATED") << std::endl;
    std::cout << "Player 2 has won! Congratulations!" << std::endl;
    std::cout << config_.getConfig("D_BORDER_D") << std::endl;
    winner_id_ = 2;
    return true;
  }
  else if (player2_->getHealth() <= 0)
  {
    std::cout << "\n" << config_.getConfig("D_BORDER_GAME_END") << std::endl;
    std::cout << config_.getConfig("D_END_PLAYER_DEFEATED") << std::endl;
    std::cout << "Player 1 has won! Congratulations!" << std::endl;
    std::cout << config_.getConfig("D_BORDER_D") << std::endl;
    winner_id_ = 1;
    return true;
  }

  else if (round_counter_ >= max_rounds_)
  {
    int p1Health = player1_->getHealth();
    int p2Health = player2_->getHealth();
    std::cout << "\n" << config_.getConfig("D_BORDER_GAME_END") << std::endl;
    std::cout << config_.getConfig("D_END_MAX_ROUNDS") << std::endl;
    if (p1Health > p2Health)
    {
      std::cout << "Player 1 has won! Congratulations!" << std::endl;
      winner_id_ = 1;
    }
    else if (p2Health > p1Health)
    {
      std::cout << "Player 2 has won! Congratulations!" << std::endl;
      winner_id_ = 2;
    }
    else
    {
      std::cout << config_.getConfig("D_TIE") << std::endl;
      winner_id_ = 0;
    }
    std::cout << config_.getConfig("D_BORDER_D") << std::endl;
    return true;
  }

  return false;
}


int Game::getOpponentId(int player_id) const
{
  if (player_id == 1)
  {
    return 2;
  }
  else
  {
    return 1;
  }
}