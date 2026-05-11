#ifndef REGISTERS_PARSER_H
#define REGISTERS_PARSER_H

#include "RegisterConfig.h"
#include <string>
#include <vector>

class RegistersParser {
public:
    static bool parse(const std::string &path, RegisterConfig &config, std::vector<std::string> &errors);
};

#endif
