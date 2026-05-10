#pragma once
#include "Types.h"
#include <string>
#include <vector>

class CommandLineInterface {
public:
    static int readInt(const std::string &prompt, int min, int max);
    static std::string readString(const std::string &prompt);

    static void printMenu();
    static void printWebs(const std::vector<Web> &webs);
    static void printErrors(const std::vector<std::string> &errors);
};
