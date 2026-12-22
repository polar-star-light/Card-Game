//--------------------------------------------------------------------------------------------------------------------- 
// 
// Command.hhp
// Command class and command parsing and handling implemented here.
// 
// Group: Guli Toni 
// 
// Author: Ivanova Polina, Reisner Lorenz, Zweibrot Alexander 
//--------------------------------------------------------------------------------------------------------------------- 
// 

#ifndef COMMAND_HPP
#define COMMAND_HPP

#include <string>
#include <vector>
#include "Player.hpp"

class ConfigParser;
class Game;

enum class CommandType
{
  UNKNOWN,
  QUIT,
  HELP,
  GRAVEYARD,
  BOARD,
  HAND,
  INFO,
  REDRAW,
  STATUS,
  DONE,
  BATTLE,
  CREATURE,
  SPELL,
  RECALL
};

class Command
{
  private:
    CommandType type_;
    std::vector<std::string> args_;

  public:

//--------------------------------------------------------------------------------------------------------------------- 
/// 
/// Default constructor for the Command class. Initializes the command type to UNKNOWN which is changed accordingly
/// at after parsing the command. 
//--------------------------------------------------------------------------------------------------------------------- 
    Command() : type_(CommandType::UNKNOWN) {}


//--------------------------------------------------------------------------------------------------------------------- 
/// 
/// Copy constructor for the Command class. 
/// 
/// @param other The Command object to copy from. 
//--------------------------------------------------------------------------------------------------------------------- 
    Command(const Command& other) = default;

//--------------------------------------------------------------------------------------------------------------------- 
/// 
/// Destructor for the Command class. 
//--------------------------------------------------------------------------------------------------------------------- 
    ~Command() = default;


//--------------------------------------------------------------------------------------------------------------------- 
/// 
/// Parses a command based on the current attacker and configuration parser. 
/// 
/// @param currentAttacker The Id of the current attacker. 
/// @param config_parser The configuration parser for corresponding print messages. 
/// @return True if the command was successfully processed. 
//--------------------------------------------------------------------------------------------------------------------- 
    bool getCommand(int currentAttacker, const ConfigParser& config_parser);


//--------------------------------------------------------------------------------------------------------------------- 
/// 
/// Validates the command arguments using the configuration parser. 
/// 
/// @param args A vector of strings for the command arguments stored as seperate words. 
/// @param config_parser The configuration parser for message printing. 
/// @return True if the arguments are valid. 
//--------------------------------------------------------------------------------------------------------------------- 
    bool validate(std::vector<std::string>& args, const ConfigParser& config_parser);


//--------------------------------------------------------------------------------------------------------------------- 
/// 
/// Sets the command type and arguments after validation. 
/// 
/// @param type The type of the command. 
/// @param args A vector of strings representing the command arguments. 
/// @param config_parser The configuration parser which is passed on. 
//--------------------------------------------------------------------------------------------------------------------- 
    void setCommand(CommandType type, const std::vector<std::string>& args, const ConfigParser& config_parser);


//--------------------------------------------------------------------------------------------------------------------- 
/// 
/// Getter for the type of the command. 
/// 
/// @return The type of the command as CommandType. 
//--------------------------------------------------------------------------------------------------------------------- 
    CommandType getCommandType() const {return type_; };


//--------------------------------------------------------------------------------------------------------------------- 
/// 
/// Executes the command and applies further game logic. 
/// 
/// @param game The game object to execute the command on. 
/// @param playerId The Id of the player executing the command. 
//--------------------------------------------------------------------------------------------------------------------- 
    void execute(Game& game, int playerId);


//--------------------------------------------------------------------------------------------------------------------- 
/// 
/// Executes the hand command.
/// 
/// @param game The game object. 
/// @param playerId The Id of the player entering the command. 
//--------------------------------------------------------------------------------------------------------------------- 
    void commandHand(Game& game, int playerId);


//--------------------------------------------------------------------------------------------------------------------- 
/// 
/// Executes the redraw command. 
/// 
/// @param game The game object. 
/// @param playerId The Id of the player entering the command. 
//--------------------------------------------------------------------------------------------------------------------- 
    void commandRedraw(Game& game, int playerId);


//--------------------------------------------------------------------------------------------------------------------- 
/// 
/// Starts execution of the graveyard command. 
/// 
/// @param game The game object. 
/// @param playerId The Id of the player entering the command. 
//--------------------------------------------------------------------------------------------------------------------- 
    void commandGraveyard(Game& game, int playerId);

    void commandRecall(Game&, int player_id, const std::vector<std::string>& args);

};


    

#endif
