#ifndef LIVE_RANGE_PARSER_H
#define LIVE_RANGE_PARSER_H

#include <map>
#include <string>
#include <vector>
#include "Types.h"

/// @brief Parses a live-ranges input file into LiveRange fragments grouped by variable name.
class LiveRangeParser {
public:
    /// @brief Parses the file at path into LiveRange fragments grouped by variable name.
    /// @param path Path to the live-ranges input file.
    /// @param out Output map from variable name to its list of LiveRange fragments.
    /// @param errors Output vector for error messages.
    /// @return False if the file cannot be opened or contains parse errors.
    static bool parse(const std::string &path, std::map<std::string, std::vector<LiveRange>> &out, std::vector<std::string> &errors);

private:
    /// @brief Converts string tokens from one input line into LiveRange fragments.
    /// @param tokens Tokens parsed from a single line (the part after the colon).
    /// @param lineNo Current line number, used for error reporting.
    /// @param targetRanges Output vector to append the parsed fragments to.
    /// @param errors Output vector for syntax or bounds errors.
    static void extractRangesFromTokens(const std::vector<std::string> &tokens, int lineNo, std::vector<LiveRange> &targetRanges, std::vector<std::string> &errors);

    /// @brief Parses one non-comment line and appends the result to perVar.
    /// @param line Raw input line.
    /// @param lineNo Current line number, used for error reporting.
    /// @param perVar Output map from variable name to its accumulated LiveRange fragments.
    /// @param errors Output vector for syntax or bounds errors.
    static void parseLine(const std::string &line, int lineNo, std::map<std::string, std::vector<LiveRange>> &perVar, std::vector<std::string> &errors);
};

#endif