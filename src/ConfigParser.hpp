//---------------------------------------------------------------------------------------------------------------------
//
// ConfigParser.hpp
// ConfigParser class with all needed functions to read all needed files.
//
// Group: Guli Toni
//
// Author: Ivanova Polina, Reisner Lorenz, Zweibrot Alexander
//---------------------------------------------------------------------------------------------------------------------
//

#ifndef CONFIG_PARSER_HPP
#define CONFIG_PARSER_HPP

#include <string>
#include <unordered_map>

class ConfigParser
{
  private:
    std::unordered_map<std::string, std::string> game_config_;
    std::unordered_map<std::string, std::string> message_config_;
    
  public:
//---------------------------------------------------------------------------------------------------------------------
///
/// Default constructor for the Command class.
/// Initializes an empty configuration parser without loading any files.
//---------------------------------------------------------------------------------------------------------------------
    ConfigParser() = default;


//---------------------------------------------------------------------------------------------------------------------
///
/// Copy Constructor for the CongifParser class
///
/// @param other. Reference to the ConfigParser
//---------------------------------------------------------------------------------------------------------------------
    ConfigParser(const ConfigParser& other) = default;


//---------------------------------------------------------------------------------------------------------------------
///
/// Destructor for the ConfigParser class.
//---------------------------------------------------------------------------------------------------------------------
    ~ConfigParser() = default;


//---------------------------------------------------------------------------------------------------------------------
///
/// Places a creature back on the field or sends it to the graveyard
///
/// @param file_path. Path to the game config file
//
    void loadGameConfig(const std::string& file_path);


//---------------------------------------------------------------------------------------------------------------------
///
/// Places a creature back on the field or sends it to the graveyard
///
/// @param file_path. Path to the message config file
//
    void loadMessageConfig(const std::string& file_path);


//---------------------------------------------------------------------------------------------------------------------
///
/// Places a creature back on the field or sends it to the graveyard
///
/// @param key. look up key for a config/message
///
/// @return the value/string associated with the given key
//
    std::string getConfig(const std::string& key) const;


//---------------------------------------------------------------------------------------------------------------------
///
/// Checks that the right amount of arguments were passed
///
/// @param argc_. argument count
//
    void checkCommandLineArguments(int argc_);
};

#endif