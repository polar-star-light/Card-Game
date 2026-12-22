//--------------------------------------------------------------------------------------------------------------------- 
// 
// Error.cpp
// 
// Group: Guli Toni 
// 
// Author: Ivanova Polina, Reisner Lorenz, Zweibrot Alexander 
//--------------------------------------------------------------------------------------------------------------------- 
// 

#include "Error.hpp"
#include "ConfigParser.hpp"

#include <iostream>

void Error::throwError(Error::TerminatingError error, const std::string& file_path)
{
  switch(error)
  {
    case TerminatingError::SUCCESS:
      throw TerminatingError::SUCCESS;
      break;
    case TerminatingError::MEMORY_FAILED:
      std::cout << "[ERROR] Not enough memory!" << std::endl;
      throw TerminatingError::MEMORY_FAILED;
      break;
    case TerminatingError::WRONG_NUM_OF_PARAM:
      std::cout << "[ERROR] Wrong number of parameters." << std::endl;
      throw TerminatingError::WRONG_NUM_OF_PARAM;
      break;
    case TerminatingError::INVALID_FILE:
      std::cout << "[ERROR] Invalid file (" << file_path << ")." << std::endl;
      throw TerminatingError::INVALID_FILE;
      break;
  }
}


int Error::getExitCode(Error::TerminatingError error)
{
  switch(error)
  {
    case Error::TerminatingError::SUCCESS:
      return 0;
    case Error::TerminatingError::MEMORY_FAILED:
      return 1;
    case Error::TerminatingError::WRONG_NUM_OF_PARAM:
      return 2;
    case Error::TerminatingError::INVALID_FILE:
      return 3;
  }
}


void Error::throwError(Error::CommandError error, const ConfigParser& config_parser)
{
  switch(error)
  {
    case CommandError::E_UNKNOWN_COMMAND:
      std::cout << "[ERROR] " << config_parser.getConfig("E_UNKNOWN_COMMAND") << std::endl;
      throw CommandError::E_UNKNOWN_COMMAND;
      break;
    case CommandError::E_INVALID_PARAM_COUNT:
      std::cout << "[ERROR] " << config_parser.getConfig("E_INVALID_PARAM_COUNT") << std::endl;
      throw CommandError::E_INVALID_PARAM_COUNT;
      break;
    case CommandError::E_MISSING_CARD:
      std::cout << "[ERROR] " << config_parser.getConfig("E_MISSING_CARD") << std::endl;
      throw CommandError::E_MISSING_CARD;
      break;
    case CommandError::E_INVALID_CARD:
      std::cout << "[ERROR] " << config_parser.getConfig("E_INVALID_CARD") << std::endl;
      throw CommandError::E_INVALID_CARD;
      break;
    case CommandError::E_INVALID_SLOT:
      std::cout << "[ERROR] " << config_parser.getConfig("E_INVALID_SLOT") << std::endl;
      throw CommandError::E_INVALID_SLOT;
      break;
    case CommandError::E_REDRAW_DISABLED:
      std::cout << "[ERROR] " << config_parser.getConfig("E_REDRAW_DISABLED") << std::endl;
      throw CommandError::E_REDRAW_DISABLED;
      break;
    case CommandError::E_REDRAW_NOT_ENOUGH_CARDS:
      std::cout << "[ERROR] " << config_parser.getConfig("E_REDRAW_NOT_ENOUGH_CARDS") << std::endl;
      throw CommandError::E_REDRAW_NOT_ENOUGH_CARDS;
      break;
    case CommandError::E_NOT_IN_HAND:
      std::cout << "[ERROR] " << config_parser.getConfig("E_NOT_IN_HAND") << std::endl;
      throw CommandError::E_NOT_IN_HAND;
      break;
    case CommandError::E_NOT_CREATURE:
      std::cout << "[ERROR] " << config_parser.getConfig("E_NOT_CREATURE") << std::endl;
      throw CommandError::E_NOT_CREATURE;
      break;
    case CommandError::E_NOT_SPELL:
      std::cout << "[ERROR] " << config_parser.getConfig("E_NOT_SPELL") << std::endl;
      throw CommandError::E_NOT_SPELL;
      break;
    case CommandError::E_INVALID_PARAM_COUNT_SPELL:
      std::cout << "[ERROR] " << config_parser.getConfig("E_INVALID_PARAM_COUNT_SPELL") << std::endl;
      throw CommandError::E_INVALID_PARAM_COUNT_SPELL;
      break;
    case CommandError::E_NOT_IN_FIELD:
      std::cout << "[ERROR] " << config_parser.getConfig("E_NOT_IN_FIELD") << std::endl;
      throw CommandError::E_NOT_IN_FIELD;
      break;
    case CommandError::E_FIELD_EMPTY:
      std::cout << "[ERROR] " << config_parser.getConfig("E_FIELD_EMPTY") << std::endl;
      throw CommandError::E_FIELD_EMPTY;
      break;
    case CommandError::E_CREATURE_CANNOT_BATTLE:
      std::cout << "[ERROR] " << config_parser.getConfig("E_CREATURE_CANNOT_BATTLE") << std::endl;
      throw CommandError::E_CREATURE_CANNOT_BATTLE;
      break;
    case CommandError::E_NOT_IN_BATTLE:
      std::cout << "[ERROR] " << config_parser.getConfig("E_NOT_IN_BATTLE") << std::endl;
      throw CommandError::E_NOT_IN_BATTLE;
      break;
    case CommandError::E_BATTLE_OCCUPIED:
      std::cout << "[ERROR] " << config_parser.getConfig("E_BATTLE_OCCUPIED") << std::endl;
      throw CommandError::E_BATTLE_OCCUPIED;
      break;
    case CommandError::E_FIELD_OCCUPIED:
      std::cout << "[ERROR] " << config_parser.getConfig("E_FIELD_OCCUPIED") << std::endl;
      throw CommandError::E_FIELD_OCCUPIED;
      break;
    case CommandError::E_INVALID_SLOT_SPELL:
      std::cout << "[ERROR] " << config_parser.getConfig("E_INVALID_SLOT_SPELL") << std::endl;
      throw CommandError::E_INVALID_SLOT_SPELL;
      break;
    case CommandError::E_TARGET_EMPTY:
      std::cout << "[ERROR] " << config_parser.getConfig("E_TARGET_EMPTY") << std::endl;
      throw CommandError::E_TARGET_EMPTY;
      break;
    case CommandError::E_NOT_IN_GRAVEYARD:
      std::cout << "[ERROR] " << config_parser.getConfig("E_NOT_IN_GRAVEYARD") << std::endl;
      throw CommandError::E_NOT_IN_GRAVEYARD;
      break;
    case CommandError::E_NOT_ENOUGH_MANA:
      std::cout << "[ERROR] " << config_parser.getConfig("E_NOT_ENOUGH_MANA") << std::endl;
      throw CommandError::E_NOT_ENOUGH_MANA;
      break;
    case CommandError::E_DEFAULT:
      break;
  }
}
