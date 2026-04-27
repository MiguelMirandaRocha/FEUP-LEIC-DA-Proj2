#ifndef DATA_PARSER_H
#define DATA_PARSER_H

#include <map>
#include <string>
#include <vector>
#include "Types.h"

class DataParser {
public:
    static bool parseLiveRangesFile(const std::string &path, std::vector<Web> &out, std::vector<std::string> &errors);
private:
    static std::string trim(const std::string &s);

    static std::vector<std::string> splitCSV(const std::string &s);

    static std::vector<Web> buildWebs(std::map<std::string, std::vector<LiveRange>> &perVar);

    static std::vector<Web> createWebsFromRanges(const std::string& varName, std::vector<LiveRange>& sortedRanges);

    static void extractRangesFromTokens(const std::vector<std::string>& tokens, int lineNo, 
        std::vector<LiveRange>& targetRanges, std::vector<std::string>& errors, LiveRange& cur, bool& inRange);

        
    static void parseLine(const std::string& line, int lineNo, std::map<std::string, std::vector<LiveRange>>& perVar, 
        std::map<std::string, LiveRange>& activeRanges, std::map<std::string, bool>& inRangeFlags, std::vector<std::string>& errors);
};

#endif