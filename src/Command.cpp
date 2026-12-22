//--------------------------------------------------------------------------------------------------------------------- 
// 
// Command.cpp
// 
// Group: Guli Toni 
// 
// Author: Ivanova Polina, Reisner Lorenz, Zweibrot Alexander 
//--------------------------------------------------------------------------------------------------------------------- 
// 

#include "Command.hpp"
#include "Card.hpp"
#include "Utils.hpp"
#include "Error.hpp"
#include "Game.hpp"

#include <algorithm>
#include <cctype>
#include <regex>

bool Command::getCommand(int currentAttacker, const ConfigParser& config_parser)
{
    std::string command_input;
    std::cout << "\nP" << currentAttacker << "> ";
    std::getline(std::cin, command_input);
    command_input = Utils::trimString(command_input);
    command_input = Utils::toLowerCase(command_input);

    std::vector<std::string> args = Utils::splitString(command_input);
    if(args.empty())
    {
      Error::throwError(Error::CommandError::E_UNKNOWN_COMMAND, config_parser);
    }
    return validate(args, config_parser);
}


bool Command::validate(std::vector<std::string>& args, const ConfigParser& config_parser)
{
  if(args[0] == "quit")
  {
    setCommand(CommandType::QUIT, args, config_parser);
  }
  else if(args[0] == "help")
  {
    setCommand(CommandType::HELP, args, config_parser);
  }
  else if(args[0] == "graveyard")
  {
    setCommand(CommandType::GRAVEYARD, args, config_parser);
  }
  else if(args[0] == "board")
  {
    setCommand(CommandType::BOARD, args, config_parser);
  }
  else if(args[0] == "hand")
  {
    setCommand(CommandType::HAND, args, config_parser);
  }
  else if(args[0] == "info")
  {
    setCommand(CommandType::INFO, args, config_parser);
  }
  else if(args[0] == "redraw")
  {
    setCommand(CommandType::REDRAW, args, config_parser);
  }
  else if(args[0] == "status")
  {
    setCommand(CommandType::STATUS, args, config_parser);
  }
  else if(args[0] == "done")
  {
    setCommand(CommandType::DONE, args, config_parser);
  }
  else if(args[0] == "battle")
  {
    setCommand(CommandType::BATTLE, args, config_parser);
  }
  else if(args[0] == "creature")
  {
    setCommand(CommandType::CREATURE, args, config_parser);
  }
  else if(args[0] == "spell")
  {
    setCommand(CommandType::SPELL, args, config_parser);
  }
  else if(args[0] == "recall")
  {
    setCommand(CommandType::RECALL, args, config_parser);
  }
  else
  {
    Error::throwError(Error::CommandError::E_UNKNOWN_COMMAND, config_parser);
  }
  return true;
}


void Command::setCommand(CommandType type, const std::vector<std::string>& args,const ConfigParser& config_parser)
{
  switch (type)
  {
    case CommandType::QUIT:
    case CommandType::HELP:
    case CommandType::GRAVEYARD:
    case CommandType::BOARD:
    case CommandType::HAND:
    case CommandType::REDRAW:
    case CommandType::STATUS:
    case CommandType::DONE:
      if (args.size() != 1)
      {
        Error::throwError(Error::CommandError::E_INVALID_PARAM_COUNT, config_parser);
      }
      break;
    
    case CommandType::INFO:
      if (args.size() != 2)
      {
        Error::throwError(Error::CommandError::E_INVALID_PARAM_COUNT, config_parser);
      }
      break;
    
    case CommandType::BATTLE:
      if (args.size() != 3)
      {
        Error::throwError(Error::CommandError::E_INVALID_PARAM_COUNT, config_parser);
      }
      break;

    case CommandType::CREATURE:
      if (args.size() != 3)
      {
        Error::throwError(Error::CommandError::E_INVALID_PARAM_COUNT, config_parser);
      }
      break;

    case CommandType::SPELL:
      if (args.size() == 1)
      {
        Error::throwError(Error::CommandError::E_MISSING_CARD, config_parser);
      }
      break;
    
    case CommandType::RECALL:
      if (args.size() != 2)
      {
        Error::throwError(Error::CommandError::E_INVALID_PARAM_COUNT, config_parser);
      }
      break;
    
    default:
      break;
  }

  type_ = type;
  args_ = args;
}


void printHelp()
{
  std::cout << "=== Commands ============================================================================\n"
    << "- help\n"
    << "    Prints this help text.\n"
    << "\n"
    << "- quit\n"
    << "    Terminates the game.\n"
    << "\n"
    << "- battle <FIELD_SLOT> <BATTLE_SLOT>\n"
    << "    Moves a creature from a Field Zone slot into a Battle Zone slot.\n"
    << "    <FIELD_SLOT>: Current slot of the creature (F1, ..., F7)\n"
    << "    <BATTLE_SLOT>: Battle slot for the creature (B1, ..., B7)\n"
    << "\n"
    << "- board\n"
    << "    Toggles the board printing.\n"
    << "\n"
    << "- creature <HAND_CARD_ID> <FIELD_SLOT>\n"
    << "    Places a creature from your hand into a Field Zone slot.\n"
    << "    <HAND_CARD_ID>: The ID of the creature card in your hand\n"
    << "    <FIELD_SLOT>: The Field Zone slot to place the creature in\n"
    << "\n"
    << "- done\n"
    << "    Ends your turn for this round.\n"
    << "\n"
    << "- graveyard\n"
    << "    Prints all the cards in your graveyard.\n"
    << "\n"
    << "- hand\n"
    << "    Prints your hand cards.\n"
    << "\n"
    << "- info <CARD_ID>\n"
    << "    Prints card information.\n"
    << "    <CARD_ID>: The ID of the card to be inspected\n"
    << "\n"
    << "- redraw\n"
    << "    Discards all hand cards and draws the same amount minus one from your deck.\n"
    << "\n"
    << "- spell <HAND_CARD_ID> [<TARGET_SLOT>|<GRAVEYARD_CARD_ID>]\n"
    << "    Casts a spell from your hand.\n"
    << "    <HAND_CARD_ID>: The ID of the spell in your hand\n"
    << "    <TARGET_SLOT>: The slot to target with a target spell\n"
    << "    <GRAVEYARD_CARD_ID>: The ID of a card in the graveyard to cast a graveyard spell on\n"
    << "\n"
    << "- status\n"
    << "    Prints general information about both players.\n"
    << "\n"
    << "=========================================================================================\n";
}


//--------------------------------------------------------------------------------------------------------------------- 
/// 
/// Prints information about a card of the game. 
/// 
/// @param card_id The Id of the card to print the information for. 
/// @param game The game object with the corresponding the card data. 
//--------------------------------------------------------------------------------------------------------------------- 
void printInfo(std::string card_id, Game& game)
{
  ConfigParser config = game.getConfig();
  try
  {
    Creature c = game.getCreature(card_id);
    std::cout << config.getConfig("D_BORDER_INFO") << std::endl;
    std::cout << c.getName() << " [" << c.getId() << "] ("<< c.getManaCost() << " mana)" << std::endl;
    std::cout << "Type: Creature" << std::endl;
    std::cout << "Base Attack: " << c.getBaseAttack() << std::endl;
    std::cout << "Base Health: " << c.getBaseHealth() << std::endl;
    std::cout << "Base Traits: " << c.getBaseTraitsString() << std::endl;
    std::cout << game.getConfig().getConfig("D_BORDER_D") << std::endl;
  }
  catch(Error::CommandError)
  {
    Spell s = game.getSpell(card_id);
    card_id = Utils::toUpper(card_id);
    std::string mana_cost = std::to_string(s.getManaCost());

    if (mana_cost == "-1")
    {
      mana_cost = "XX";
    }

    std::cout << game.getConfig().getConfig("D_BORDER_INFO") << std::endl;
    std::cout << s.getName() << " [" << s.getId() << "] (" << mana_cost << " mana)" << std::endl;
    std::cout << "Type: Spell" << std::endl;
    std::cout << "Effect: " << config.getConfig("D_" + card_id) << std::endl;
    std::cout << game.getConfig().getConfig("D_BORDER_D") << std::endl;
  }
}


//--------------------------------------------------------------------------------------------------------------------- 
/// 
/// Prints the current status of the game according to the requirements. 
/// 
/// @param game The game object withg the current game stats. 
//--------------------------------------------------------------------------------------------------------------------- 
void printStatus(Game& game)
{
  const std::string role_player_1 = (game.getCurrentAttacker() == 1) ? "Attacker" : "Defender";
  const int health_player_1 = game.getPlayer1().getHealth();
  const int mana_player_1 = game.getPlayer1().getMana();
  const int mana_pool_size = game.getManaPoolSize();
  const int deck_player_1 = game.getPlayer1().getDeckSize();
  const int graveyard_size_p1 = game.getPlayer1().getGraveyardSize();

  const std::string role_player_2 = (game.getCurrentAttacker() == 2) ? "Attacker" : "Defender";
  const int health_player_2 = game.getPlayer2().getHealth();
  const int mana_player_2 = game.getPlayer2().getMana();
  const int deck_player_2 = game.getPlayer2().getDeckSize();
  const int graveyard_size_p2 = game.getPlayer2().getGraveyardSize();

  std::cout << game.getConfig().getConfig("D_BORDER_STATUS") << std::endl;
  std::cout << "Player 1" << std::endl;
  std::cout << "Role: " << role_player_1 << std::endl;
  std::cout << "Health: " << health_player_1 << std::endl;
  std::cout << "Mana: " << mana_player_1 << " / " << mana_pool_size << std::endl;
  std::cout << "Remaining Deck: " << deck_player_1 << " card(s)" << std::endl;
  std::cout << "Graveyard Size: " << graveyard_size_p1 << " card(s)" << std::endl;

  std::cout << game.getConfig().getConfig("D_BORDER_C") << std::endl;
  std::cout << "Player 2" << std::endl;
  std::cout << "Role: " << role_player_2 << std::endl;
  std::cout << "Health: " << health_player_2 << std::endl;
  std::cout << "Mana: " << mana_player_2 << " / " << mana_pool_size << std::endl;
  std::cout << "Remaining Deck: " << deck_player_2 << " card(s)" << std::endl;
  std::cout << "Graveyard Size: " << graveyard_size_p2 << " card(s)" << std::endl;
  std::cout << game.getConfig().getConfig("D_BORDER_D") << std::endl;
}


//--------------------------------------------------------------------------------------------------------------------- 
/// 
/// Executes the done command, indicating that the player has finished their turn.
/// Further Game logic like trait handling and mana refill is applied. 
/// 
/// @param game The game object to update the game state. 
/// @param playerId The Id of the player entering the command. 
//--------------------------------------------------------------------------------------------------------------------- 
void executeDoneCommand(Game& game, int playerId)
{
  GameBoard& board = game.getBoard();
  Player& current_player = game.getPlayerById(playerId);
  int round_count = game.getRoundCount();
  current_player.setProhibitRedraw(true);

  for (auto& [slot, creature] : board.getBattleZone(current_player.getPlayerId()))
  {

    if (creature)
    {
      if (round_count % 2 == 1 && creature->hasTrait(TraitType::REGENERATE) &&
          creature->getCurrentHealth() < creature->getBaseHealth())
      {
        creature->setCurrentHealth(creature->getBaseHealth());
        std::cout << "[INFO] " << game.getConfig().getConfig("I_REGENERATE") << std::endl;
      }

      if (creature->hasTrait(TraitType::POISONED))
      {
        creature->reduceCurrentHealth(1);
        std::cout << "[INFO] " << game.getConfig().getConfig("I_POISONED") << std::endl;
        if (creature->getCurrentHealth() <= 0)
        {
          current_player.addToGraveyard(creature, board);
        }
      }
    }
  }

  for (auto& [slot, creature] : board.getFieldZone(current_player.getPlayerId()))
  {
    if (creature)
    {
      if (round_count % 2 == 1 && creature->hasTrait(TraitType::REGENERATE) &&
          creature->getCurrentHealth() < creature->getBaseHealth())
      {
        creature->setCurrentHealth(creature->getBaseHealth());
        std::cout << "[INFO] " << game.getConfig().getConfig("I_REGENERATE") << std::endl;
      }

      if (creature->hasTrait(TraitType::POISONED))
      {
        creature->reduceCurrentHealth(1);
        std::cout << "[INFO] " << game.getConfig().getConfig("I_POISONED") << std::endl;
        if (creature->getCurrentHealth() <= 0)
        {
          current_player.addToGraveyard(creature, board);
        }
      }
    }
  }
  
  if (game.isBoardPrintingEnabled())
  {
    board.printBoard(game.getCurrentAttacker(), game.getCurrentDefender());
  }
}


//--------------------------------------------------------------------------------------------------------------------- 
/// 
/// Places a creature on the players field zone. Therefore performs checks and handles Errors.
/// 
/// @param game The game object. 
/// @param playerId The Id of the player executing. 
/// @param args Vector of strings representing the arguments for the command. 
//--------------------------------------------------------------------------------------------------------------------- 
void executeCreatureCommand(Game& game, int playerId, const std::vector<std::string>& args)
{
  const ConfigParser& config = game.getConfig();
  Player& player = game.getPlayerById(playerId);
  GameBoard& board = game.getBoard();

  std::string cardId = args[1];
  std::string targetSlot = args[2];

  if (!game.isCardIdValid(cardId))
  {
    Error::throwError(Error::CommandError::E_INVALID_CARD, config);
  }

  std::transform(cardId.begin(), cardId.end(), cardId.begin(), ::toupper);

  if (!GameBoard::isValidSlot(targetSlot))
  {
    Error::throwError(Error::CommandError::E_INVALID_SLOT, config);
  }

  if (!player.hasCardInHand(cardId))
  {
    Error::throwError(Error::CommandError::E_NOT_IN_HAND, config);
  }

  std::shared_ptr<Card> card = player.getCardFromHand(cardId);
  std::shared_ptr<Creature> creatureCard = std::dynamic_pointer_cast<Creature>(card);

  if (!creatureCard)
  {
    Error::throwError(Error::CommandError::E_NOT_CREATURE, config);
  }

  if(targetSlot[0] != 'F')
  {
    Error::throwError(Error::CommandError::E_NOT_IN_FIELD, config);
  }

  if (player.getMana() < card->getManaCost())
  {
    Error::throwError(Error::CommandError::E_NOT_ENOUGH_MANA, config);
  }

  if (!board.isSlotEmpty(targetSlot, playerId))
  {
    Error::throwError(Error::CommandError::E_FIELD_OCCUPIED, config);
  }

  board.placeCreature(targetSlot, playerId, creatureCard);

  // for haste trait:
  int current_round = game.getRoundCount();

  creatureCard->setRoundEntered(current_round);

  player.decreaseMana(card->getManaCost());

  player.removeCardFromHand(cardId);

  std::string infoKey = "I_" + cardId;
  std::cout << "[INFO] " << config.getConfig(infoKey) << std::endl;

  player.setProhibitRedraw(true);
}


//--------------------------------------------------------------------------------------------------------------------- 
/// 
/// Handles the effects of challenger trait during the creature placement. 
/// 
/// @param game The game object to apply the trait effect. 
/// @param battle_slot The battle slot where the creature is placed. 
/// @param player_id The Id of the player owning the creature. 
/// @param traits_of_creature A string for the traits of the creature. 
//--------------------------------------------------------------------------------------------------------------------- 
void handleChallengerTrait(Game& game, std::string battle_slot, int player_id, std::string traits_of_creature)
{
  const ConfigParser& config = game.getConfig();
  GameBoard& board = game.getBoard();
  int lane = std::stoi(battle_slot.substr(1));
  int opponent_id;
  
  if (player_id == 1)
  {
    opponent_id = 2;
  }
  else 
  {
    opponent_id = 1;
  }

  std::string opponent_field_slot = "F" + std::to_string(lane);

  if (traits_of_creature.find("Challenger") != std::string::npos)
  {
    if (!board.isSlotEmpty(opponent_field_slot, opponent_id))
    {
      std::cout << "[INFO] " << config.getConfig("I_CHALLENGER") << std::endl;
      board.moveCreatureToBattleZone(opponent_id, opponent_field_slot, battle_slot);
    }
  }
}


//--------------------------------------------------------------------------------------------------------------------- 
/// 
/// Executes the battle command, which moves a creature to battle zone and deals with traits. 
/// 
/// @param game The game object. 
/// @param playerId The Id of the player executing the battle command. 
/// @param args A vector of strings representing the arguments for the command. 
//--------------------------------------------------------------------------------------------------------------------- 
void executeBattleCommand(Game& game, int playerId, const std::vector<std::string>& args)
{
  const ConfigParser& config = game.getConfig();
  GameBoard& board = game.getBoard();
  Player& player = game.getPlayerById(playerId);

  std::string fieldSlot = args[1];
  std::string battleSlot = args[2];

  if (!GameBoard::isValidSlot(fieldSlot) || !GameBoard::isValidSlot(battleSlot))
  {
    Error::throwError(Error::CommandError::E_INVALID_SLOT, config);
  }

  if (fieldSlot[0] != 'F')
  {
    Error::throwError(Error::CommandError::E_NOT_IN_FIELD, config);
  }

  if (battleSlot[0] != 'B')
  {
    Error::throwError(Error::CommandError::E_NOT_IN_BATTLE, config);
  }
  std::shared_ptr<Creature> creature = board.getCreatureFromFieldSlot(playerId, fieldSlot);
  if (!creature)
  {
    Error::throwError(Error::CommandError::E_FIELD_EMPTY, config);
  }

  if (!board.isBattleSlotEmpty(playerId, battleSlot))
  {
    Error::throwError(Error::CommandError::E_BATTLE_OCCUPIED, config);
  }

  // for challenger trait
  std::string traits = creature->getBaseTraitsString();
  handleChallengerTrait(game, battleSlot, playerId, traits);

  // for haste trait
  if (traits.find("Haste") != std::string::npos)
  {
    if (creature->getRoundEntered() == game.getRoundCount())
    {
      std::cout << "[INFO] " << config.getConfig("I_HASTE") << std::endl;
    }
  }

  board.moveCreatureToBattleZone(playerId, fieldSlot, battleSlot);
  player.setProhibitRedraw(true);
}


//--------------------------------------------------------------------------------------------------------------------- 
/// 
/// Checks for specific errors related to the casting of a spell card. This includes validating the target, 
/// player mana etc as in the requirements to ensure the spell can be cast successfully. 
/// 
/// @param spell_card A shared pointer to the spell card. 
/// @param target A reference to the target of the spell. 
/// @param player The player attempting to cast the spell. 
/// @param game The game object. 
/// @param player_id The Id of the player. 
/// @param args A vector of strings representing parameters for the spell. 
//--------------------------------------------------------------------------------------------------------------------- 
void checkForSpecificErrors(std::shared_ptr<Spell> spell_card, std::string& target, Player& player, Game& game, 
                            int player_id, std::vector<std::string>& args)
{
  const ConfigParser& config = game.getConfig();
  GameBoard& board = game.getBoard();
  int command_player = player_id;
  std::regex slot_regex("O?(F|B)[1-7]");
  target = Utils::toUpper(target);

  switch (spell_card->getSpellType())
  {
    case SpellType::GENERAL:
      if (args.size() != 2)
      {
        Error::throwError(Error::CommandError::E_INVALID_PARAM_COUNT_SPELL, config);
      }
      if (player.getMana() < spell_card->getManaCost())
      {
        Error::throwError(Error::CommandError::E_NOT_ENOUGH_MANA, config);
      }
      spell_card->applyGeneralSpell(game, player_id);
      break;

    case SpellType::TARGET:
      if (target.empty() || args.size() > 3)
      {
        Error::throwError(Error::CommandError::E_INVALID_PARAM_COUNT_SPELL, config);
      }
      if (!std::regex_match(target, slot_regex))
      {
        Error::throwError(Error::CommandError::E_INVALID_SLOT_SPELL, config);
      }
      if (target[0] == 'O')
      {
        player_id = game.getOpponentId(player_id);
        target = target.substr(1);
      }
      if (target[0] == 'F')
      {
        if (board.isSlotEmpty(target, player_id))
        {
          Error::throwError(Error::CommandError::E_TARGET_EMPTY, config);
        }
      }
      if (target[0] == 'B')
      {
        if (board.isBattleSlotEmpty(player_id, target))
        {
          Error::throwError(Error::CommandError::E_TARGET_EMPTY, config);
        }
      }
      if (player.getMana() < spell_card->getManaCost())
      {
        Error::throwError(Error::CommandError::E_NOT_ENOUGH_MANA, config);
      }
      spell_card->applyTargetSpell(game, player_id, target, command_player);
      break;

    case SpellType::GRAVEYARD:
      if (target.empty() || args.size() > 3)
      {
        Error::throwError(Error::CommandError::E_INVALID_PARAM_COUNT_SPELL, config);
      }
      if(!player.findCardInGraveyard(target))
      {
        Error::throwError(Error::CommandError::E_NOT_IN_GRAVEYARD, config);
      }
      if (player.getMana() < spell_card->getManaCost())
      {
        Error::throwError(Error::CommandError::E_NOT_ENOUGH_MANA, config);
      }
      spell_card->applyGraveyardSpell(game, player_id, target);
      break;
  }
}

//--------------------------------------------------------------------------------------------------------------------- 
/// 
/// Starts the execution of a spell command. Further checks of the input command and target vallidation as well as
/// error and effect handling will be applied in called helper functions.
/// 
/// @param game The game object for further getters. 
/// @param player_id The Id of the player that entered the command. 
/// @param args A vector of strings containing the arguments for the command. 
//--------------------------------------------------------------------------------------------------------------------- 
void executeSpellCommand(Game& game, int player_id, std::vector<std::string>& args)
{
  const ConfigParser& config = game.getConfig();
  Player& player = game.getPlayerById(player_id);
  std::string card_id = args[1];
  std::string target = (args.size() > 2) ? args[2] : "";

  if (!game.isCardIdValid(card_id))
  {
    Error::throwError(Error::CommandError::E_INVALID_CARD, config);
  }

  std::transform(card_id.begin(), card_id.end(), card_id.begin(), ::toupper);

  if (!player.hasCardInHand(card_id))
  {
    Error::throwError(Error::CommandError::E_NOT_IN_HAND, config);
  }

  std::shared_ptr<Card> card = player.getCardFromHand(card_id);
  std::shared_ptr<Spell> spell_card = std::dynamic_pointer_cast<Spell>(card);

  if (!spell_card)
  {
    Error::throwError(Error::CommandError::E_NOT_SPELL, config);
  }
  checkForSpecificErrors(spell_card, target, player, game, player_id, args);

  std::string info_key = "I_" + card_id;
  std::cout << "[INFO] " << config.getConfig(info_key) << std::endl;

  player.setProhibitRedraw(true);
}


void Command::execute(Game& game, int PlayerId)
{
  switch(type_)
  {
    case CommandType::QUIT:
      Error::throwError(Error::TerminatingError::SUCCESS);
      break;
    case CommandType::HELP:
      printHelp();
      break;
    case CommandType::GRAVEYARD:
      commandGraveyard(game, PlayerId);
      break;
    case CommandType::BOARD:
      game.toggleBoardPrinting();
      if (game.isBoardPrintingEnabled())
      {
        game.getBoard().printBoard(game.getCurrentAttacker(), game.getCurrentDefender());
      }
      break;
    case CommandType::HAND:
      commandHand(game, PlayerId);
      break;
    case CommandType::INFO:
      printInfo(args_[1], game);
      break;
    case CommandType::REDRAW:
      commandRedraw(game, PlayerId);
      break;
    case CommandType::STATUS:
      printStatus(game);
      break;
    case CommandType::DONE:
      executeDoneCommand(game, PlayerId);
      break;
    case CommandType::BATTLE:
      executeBattleCommand(game, PlayerId, args_);
      break;
    case CommandType::CREATURE:
      executeCreatureCommand(game, PlayerId, args_);
      break;
    case CommandType::SPELL:
      executeSpellCommand(game, PlayerId, args_);
      break;
    case CommandType::RECALL:
      commandRecall(game, PlayerId, args_);
    default:
      break;
  }
}


void Command::commandHand(Game& game, int player_id)
{
  Player& current_player = game.getPlayerById(player_id);
  std::cout << "=== Hand Cards ==========================================================================";
  std::cout << std::endl;
  current_player.printCards(current_player.getHand());
  std::cout << game.getConfig().getConfig("D_BORDER_D") << std::endl;
  
}


void Command::commandRedraw(Game& game, int player_id)
{
  const ConfigParser& config = game.getConfig();
  Player& current_player = game.getPlayerById(player_id);
  if (current_player.getProhibitRedraw() == false)
  {
    current_player.redrawCards(config);
  }
  else
  {
    Error::throwError(Error::CommandError::E_REDRAW_DISABLED, config);
  }
  
}


void Command::commandGraveyard(Game& game, int player_id)
{
  Player& current_player = game.getPlayerById(player_id);
  std::cout << "=== Graveyard ===========================================================================";
  std::cout << std::endl;
  current_player.printGraveyard();
  std::cout << game.getConfig().getConfig("D_BORDER_D") << std::endl;
}


void Command::commandRecall(Game& game, int player_id, const std::vector<std::string>& args)
{
  std::string owned_slot = args[1];
  std::string upper_owned_slot = Utils::toUpper(owned_slot);
  const ConfigParser& config = game.getConfig();
  Player& player = game.getPlayerById(player_id);
  GameBoard& gameboard = game.getBoard();

  std::regex pattern("O?(F|B)[1-7]");
  if (std::regex_match(upper_owned_slot, pattern) == false)
  {
    Error::throwError(Error::CommandError::E_INVALID_SLOT, config);
  }
  if (upper_owned_slot.at(0) == 'O')
  {
    std::cout << "[ERROR] You must choose a slot on your own side of the board!\n";
    return;
  }

  std::map<std::string, std::shared_ptr<Creature>> zone;
  std::shared_ptr<Creature> creature;
  if (upper_owned_slot.at(0) == 'F')
  {
    zone = gameboard.getFieldZone(player_id);
    creature = gameboard.getCreatureFromFieldSlot(player_id, upper_owned_slot);
    player.addCreatureToHand(creature);
    gameboard.removeCreatureFromFieldSlot(upper_owned_slot, player_id);
  }
  else
  {
    zone = gameboard.getBattleZone(player_id);
    creature = gameboard.getCreatureFromBattleSlot(player_id, upper_owned_slot);
    player.addCreatureToHand(creature);
    gameboard.removeCreatureFromBattleSlot(upper_owned_slot, player_id);

  }





}