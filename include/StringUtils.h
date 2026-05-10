#ifndef STRING_UTILS_H
#define STRING_UTILS_H

#include <string>
#include <vector>
class StringUtils {
public:
    static std::string trim(const std::string &s);
    static std::vector<std::string> splitCSV(const std::string &s);
    static bool splitAtColon(const std::string &line, std::string &left, std::string &right);
};

#endif