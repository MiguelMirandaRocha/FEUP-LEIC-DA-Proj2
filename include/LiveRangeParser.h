#ifndef LIVE_RANGE_PARSER_H
#define LIVE_RANGE_PARSER_H

#include <map>
#include <string>
#include <vector>
#include "Types.h"

class LiveRangeParser {
public:
    static bool parse(const std::string &path, std::map<std::string, std::vector<LiveRange>> &out, std::vector<std::string> &errors);

private:
    static void extractRangesFromTokens(const std::vector<std::string> &tokens, int lineNo, std::vector<LiveRange> &targetRanges, std::vector<std::string> &errors);

    static void parseLine(const std::string &line, int lineNo, std::map<std::string, std::vector<LiveRange>> &perVar, std::vector<std::string> &errors);
};

#endif