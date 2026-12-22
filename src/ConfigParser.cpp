//---------------------------------------------------------------------------------------------------------------------
//
// ConfigParser.cpp
//
// Group: Guli Toni
//
// Author: Ivanova Polina, Reisner Lorenz, Zweibrot Alexander
//---------------------------------------------------------------------------------------------------------------------
//

#include "ConfigParser.hpp"
#include "Error.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>

void ConfigParser::loadGameConfig(const std::string& file_path)
{
  std::ifstream file(file_path);
  if (!file.is_open())
  {
    Error::throwError(Error::TerminatingError::INVALID_FILE, file_path);
  }
  std::string current_line;
  std::getline(file, current_line);
  if (current_line != "GAME")
  {
    Error::throwError(Error::TerminatingError::INVALID_FILE, file_path);
  }
  std::vector<std::string> config_keys = {"PLAYER_HEALTH", "MAX_ROUNDS", "DECK_SIZE", "MANA_POOL_SIZE"};
  for (const std::string& key : config_keys)
  {
    if (!std::getline(file, current_line) || current_line.empty())
    {
      Error::throwError(Error::TerminatingError::INVALID_FILE, file_path);
    }
    game_config_[key] = current_line;
  }
  if (!std::getline(file, current_line) || !current_line.empty())
  {
    Error::throwError(Error::TerminatingError::INVALID_FILE, file_path);
  }
  if (!std::getline(file, current_line) || current_line.empty())
  {
    Error::throwError(Error::TerminatingError::INVALID_FILE, file_path);
  }
  game_config_["PLAYER_1_DECK"] = current_line;
  if (!std::getline(file, current_line) || current_line.empty())
  {
    Error::throwError(Error::TerminatingError::INVALID_FILE, file_path);
  }
  game_config_["PLAYER_2_DECK"] = current_line;
  file.close();
}


void ConfigParser::loadMessageConfig(const std::string& file_path)
{
  std::ifstream file(file_path);
  if (!file.is_open())
  {
    Error::throwError(Error::TerminatingError::INVALID_FILE, file_path);
  }
  std::string current_line;
  std::getline(file, current_line);
  if (current_line != "MESSAGE")
  {
    Error::throwError(Error::TerminatingError::INVALID_FILE, file_path);
  }
  while (std::getline(file, current_line))
  {
    size_t separator_pos = current_line.find(":");
    if (separator_pos == std::string::npos)
    {
      Error::throwError(Error::TerminatingError::INVALID_FILE, file_path);
    }
    std::string key = current_line.substr(0, separator_pos);
    std::string value = current_line.substr(separator_pos + 1);
    if (key.empty() || value.empty())
    {
      Error::throwError(Error::TerminatingError::INVALID_FILE, file_path);
    }
    message_config_[key] = value;
  }
  file.close();
}


std::string ConfigParser::getConfig(const std::string& key) const
{
  auto game_it = game_config_.find(key);
  if (game_it != game_config_.end())
  {
    return game_it->second;
  }
  auto msg_it = message_config_.find(key);
  if (msg_it != message_config_.end())
  {
    return msg_it->second;
  }
  return "[ERROR] Key not found.";
}


void ConfigParser::checkCommandLineArguments(int argc)
{
  if (argc != 3)
  {
    Error::throwError(Error::TerminatingError::WRONG_NUM_OF_PARAM);
  }
}
