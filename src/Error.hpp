//--------------------------------------------------------------------------------------------------------------------- 
// 
// Error.hpp
// Own exception class implemented here.
// 
// Group: Guli Toni 
// 
// Author: Ivanova Polina, Reisner Lorenz, Zweibrot Alexander 
//--------------------------------------------------------------------------------------------------------------------- 
// 

#ifndef ERROR_HPP
#define ERROR_HPP

#include <string>
class ConfigParser;

class Error
{
  private:
  
  public:
    enum class TerminatingError
    {
      SUCCESS,
      MEMORY_FAILED,
      WRONG_NUM_OF_PARAM,
      INVALID_FILE,
    };

    enum class CommandError
    {
      E_UNKNOWN_COMMAND,
      E_INVALID_PARAM_COUNT,
      E_MISSING_CARD,
      E_INVALID_CARD,
      E_INVALID_SLOT,
      E_REDRAW_DISABLED,
      E_REDRAW_NOT_ENOUGH_CARDS,
      E_NOT_IN_HAND,
      E_NOT_CREATURE,
      E_NOT_SPELL,
      E_INVALID_PARAM_COUNT_SPELL,
      E_NOT_IN_FIELD,
      E_FIELD_EMPTY,
      E_CREATURE_CANNOT_BATTLE,
      E_NOT_IN_BATTLE,
      E_BATTLE_OCCUPIED,
      E_FIELD_OCCUPIED,
      E_INVALID_SLOT_SPELL,
      E_TARGET_EMPTY,
      E_NOT_IN_GRAVEYARD,
      E_NOT_ENOUGH_MANA,
      E_DEFAULT,
    };

//--------------------------------------------------------------------------------------------------------------------- 
/// 
/// Default constructor for the Error class. 
//--------------------------------------------------------------------------------------------------------------------- 
    Error() = default;


//--------------------------------------------------------------------------------------------------------------------- 
/// 
/// Copy constructor for the Error class. 
/// 
/// @param other The Error object to copy from. 
//--------------------------------------------------------------------------------------------------------------------- 
    Error(const Error&) = default;


//--------------------------------------------------------------------------------------------------------------------- 
/// 
/// Destructor for the Error class. 
//--------------------------------------------------------------------------------------------------------------------- 
    ~Error() = default;


//--------------------------------------------------------------------------------------------------------------------- 
/// 
/// Throws a terminating error with an optional file path if the error occurs because of a config file. 
/// 
/// @param error The TerminatingError to throw. 
/// @param file_path The file path associated with the error. 
//--------------------------------------------------------------------------------------------------------------------- 
    static void throwError(TerminatingError error, const std::string& file_path = "");


//--------------------------------------------------------------------------------------------------------------------- 
/// 
/// Returns the exit code for a given terminating error as int. 
/// 
/// @param error The TerminatingError to get the exit code for. 
/// @return The exit code associated with the error. 
//--------------------------------------------------------------------------------------------------------------------- 
    static int getExitCode(TerminatingError error);


//--------------------------------------------------------------------------------------------------------------------- 
/// 
/// Throws a command error and prints the corresponding message using the configuration parser. 
/// 
/// @param error The CommandError to throw. 
/// @param config_parser The ConfigParser object to use for the message. 
//--------------------------------------------------------------------------------------------------------------------- 
    static void throwError(CommandError error, const ConfigParser& config_parser);
};

#endif
