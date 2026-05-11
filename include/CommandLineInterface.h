#ifndef COMMANDLINEINTERFACE_H
#define COMMANDLINEINTERFACE_H
#include "Types.h"
#include "RegisterConfig.h"
#include <string>
#include <vector>

class CommandLineInterface {
public:
    static int readInt(const std::string &prompt, int min, int max);
    static std::string readString(const std::string &prompt);

    static void printMenu(bool rangesLoaded,
                          bool registersLoaded,
                          bool allocationAttempted,
                          bool allocationSucceeded,
                          const std::string &rangesPath,
                          const std::string &registersPath,
                          const RegisterConfig &registerConfig);
    static void printWebs(const std::vector<Web> &webs);
    static void printErrors(const std::vector<std::string> &errors);
};

#endif
