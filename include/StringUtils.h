#ifndef STRING_UTILS_H
#define STRING_UTILS_H

#include <string>
#include <vector>
/// @brief String parsing helpers used by the input parsers.
class StringUtils {
public:
    /// @brief Removes leading and trailing whitespace.
    /// @param s Input string.
    /// @return Trimmed copy.
    static std::string trim(const std::string &s);

    /// @brief Splits a comma-separated string into trimmed tokens.
    /// @param s Input string.
    /// @return Vector of trimmed tokens.
    static std::vector<std::string> splitCSV(const std::string &s);

    /// @brief Splits a line at the first colon into left and right trimmed parts.
    /// @param line Input line.
    /// @param left Receives the trimmed text before the colon.
    /// @param right Receives the trimmed text after the colon.
    /// @return False if no colon is found.
    static bool splitAtColon(const std::string &line, std::string &left, std::string &right);
};

#endif