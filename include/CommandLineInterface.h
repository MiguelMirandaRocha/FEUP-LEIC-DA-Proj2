#ifndef COMMANDLINEINTERFACE_H
#define COMMANDLINEINTERFACE_H
#include "Types.h"
#include "RegisterConfig.h"
#include <string>
#include <vector>

/// @brief Handles all terminal input and output for the interactive menu.
class CommandLineInterface {
public:
    /// @brief Prompts for an integer in [min, max], re-prompting on invalid input.
    /// @param prompt Text displayed to the user.
    /// @param min Minimum accepted value (inclusive).
    /// @param max Maximum accepted value (inclusive).
    /// @return Validated integer entered by the user.
    static int readInt(const std::string &prompt, int min, int max);

    /// @brief Prompts for a non-empty string.
    /// @param prompt Text displayed to the user.
    /// @return Trimmed string entered by the user.
    static std::string readString(const std::string &prompt);

    /// @brief Prints the main menu with current load and allocation state.
    /// @param rangesLoaded Whether a ranges file is loaded.
    /// @param registersLoaded Whether a registers file is loaded.
    /// @param allocationAttempted Whether allocation has been run.
    /// @param allocationSucceeded Whether the last allocation succeeded.
    /// @param rangesPath Path of the loaded ranges file.
    /// @param registersPath Path of the loaded registers file.
    /// @param registerConfig Current register configuration.
    static void printMenu(bool rangesLoaded,
                          bool registersLoaded,
                          bool allocationAttempted,
                          bool allocationSucceeded,
                          const std::string &rangesPath,
                          const std::string &registersPath,
                          const RegisterConfig &registerConfig);

    /// @brief Prints all webs with their program points.
    /// @param webs Webs to display.
    static void printWebs(const std::vector<Web> &webs);

    /// @brief Prints each error message to standard output.
    /// @param errors List of error strings to display.
    static void printErrors(const std::vector<std::string> &errors);
};

#endif
