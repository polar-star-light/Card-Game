//---------------------------------------------------------------------------------------------------------------------
//
// Class Utils; 
// Containes needed instruments for string handling etc; Only has static functions;
//
// Group: Guli Toni
//
// Author: Ivanova Polina, Reisner Lorenz, Zweibrot Alexander
//---------------------------------------------------------------------------------------------------------------------
// 
#include "Utils.hpp"
#include <sstream>


std::string Utils::toLowerCase(const std::string& string)
{
  std::string result_string = string;
  std::transform(result_string.begin(), result_string.end(), result_string.begin(), [] (unsigned char character) 
    {
      return std::tolower(character);
    }
  );
  return result_string;
}


std::string Utils::trimString(const std::string& string)
{
  size_t start = 0;
  while (start < string.length() && std::isspace(string[start]))
  {
    start++;
  }

  size_t end = string.length();
  while (end > start && std::isspace(string[end - 1]))
  {
    --end;
  }

  return string.substr(start, end - start);
}


std::string Utils::leadingZeroNumber(const int number)
{
  std::string num_string;
  if (number < 10)
  {
    num_string = "0" + std::to_string(number);
  }
  else
  {
    num_string = std::to_string(number);
  }
  return num_string;
}


std::vector<std::string> Utils::splitString(const std::string& string)
{
  std::vector<std::string> result;
  std::istringstream stream(string);
  std::string word;

  while(stream >> word)
  {
    result.push_back(word);
  }

  return result;
}


std::vector<std::string> Utils::splitStringSemicolon(const std::string& string)
{
  std::vector<std::string> result;
  std::istringstream stream(string);
  std::string word;

  while(std::getline(stream, word, ';'))
  {
    result.push_back(word);
  }

  return result;
}


std::string Utils::toUpper(const std::string& string)
{
  std::string result_string = string;
  std::transform(result_string.begin(), result_string.end(), result_string.begin(), [] (unsigned char character) 
    {
      return std::toupper(character);
    }
  );
  return result_string;
}
