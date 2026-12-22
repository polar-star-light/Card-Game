//--------------------------------------------------------------------------------------------------------------------- 
// 
// main.cpp
// 
// Group: Guli Toni 
// 
// Author: Ivanova Polina, Reisner Lorenz, Zweibrot Alexander 
//--------------------------------------------------------------------------------------------------------------------- 
// 

#include "Game.hpp"
#include "Error.hpp"
#include <iostream>

//--------------------------------------------------------------------------------------------------------------------- 
/// 
/// The main function, game instance started here and exit codes handling. 
/// 
/// @param numbers an array to check 
/// @param length The length of the array. If this text is too long you can  
///        
///  
/// @return the exit code, zero for success 
// 
int main(int argc, const char* argv[])
{

  ConfigParser config_parser;

  try
  {

    try
    {
      config_parser.checkCommandLineArguments(argc);
      Game game(argv[1], argv[2]);
      game.start();
    }
    catch(Error::TerminatingError error)
    {
      return Error::getExitCode(error);
    }

  }
  catch(std::bad_alloc& exception)
  {
    std::cout << "[ERROR] Not enough memory!" << std::endl;
    return Error::getExitCode(Error::TerminatingError::MEMORY_FAILED);
  }
  
  return 0;
}
