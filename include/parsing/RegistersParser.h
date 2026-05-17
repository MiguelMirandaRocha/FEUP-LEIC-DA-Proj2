#ifndef REGISTERS_PARSER_H
#define REGISTERS_PARSER_H

#include "RegisterConfig.h"
#include <string>
#include <vector>

/// @brief Parses a registers input file into a RegisterConfig.
class RegistersParser {
public:
    /// @brief Parses the registers input file into a RegisterConfig.
    /// @param path Path to the registers input file.
    /// @param config Output RegisterConfig populated from the file.
    /// @param errors Output vector for error messages.
    /// @return False if the file cannot be opened or contains parse errors.
    static bool parse(const std::string &path, RegisterConfig &config, std::vector<std::string> &errors);
};

#endif
