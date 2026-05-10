#ifndef REGISTERS_PARSER_H
#define REGISTERS_PARSER_H

#include <string>
#include <vector>

class RegistersParser {
public:
    static bool parse(const std::string &path, int &numRegisters, std::string &algorithm, int &algoParam, std::vector<std::string> &errors);
};

#endif