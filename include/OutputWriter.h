#ifndef OUTPUT_WRITER_H
#define OUTPUT_WRITER_H

#include "Types.h"
#include <iosfwd>
#include <string>
#include <vector>

class OutputWriter {
public:
    static bool writeToFile(const std::string &path, const std::vector<Web> &webs, bool allocationSucceeded);
    static void write(std::ostream &out, const std::vector<Web> &webs, bool allocationSucceeded);

private:
    static void writeWebs(std::ostream &out, const std::vector<Web> &webs);
    static void writeAllocation(std::ostream &out, const std::vector<Web> &webs, bool allocationSucceeded);
    static std::string formatWeb(const Web &web);
};

#endif
