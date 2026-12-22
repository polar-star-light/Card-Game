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
#ifndef UTILS_HPP
#define UTILS_HPP

#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
#include <iostream>

class Utils
{
  public:
    Utils() = delete;
    Utils(const Utils&) = delete;
    ~Utils() = delete;


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Transforms given string into lower case 
    //
    // @param std::string& string
    // @return lower case string
    static std::string toLowerCase(const std::string& string);


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // https://chatgpt.com/share/682c04bb-7fac-800e-ad79-57b793e09e67
    //
    // Removes leading and trailing whitespaces from the given string
    //
    // @param std::string& string to trim
    // @return trimmed string
    static std::string trimString(const std::string& string);


    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Adds a leading zero to numbers smaller than 10 
    //
    // @param int number
    // @return number with leading zero if needed, as a string
    static std::string leadingZeroNumber(const int number);

    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Transforms given string into upper case
    //
    // @param std::string& string to transform
    // @return string in upper case
    static std::string toUpper(const std::string& string);

    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Splits string into separate strings by whitespace
    //
    // @param std::string& string to split
    // @return vector of separated strings
    static std::vector<std::string> splitString(const std::string& string);

    //--------------------------------------------------------------------------------------------------------------------- 
    //
    // Splits string into separate strings by semicolon 
    //
    // @param std::string& string to split
    // @return vector of separated strings
    static std::vector<std::string> splitStringSemicolon(const std::string& string);


};


#endif
