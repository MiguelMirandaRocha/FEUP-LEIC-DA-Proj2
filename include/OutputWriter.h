#ifndef OUTPUT_WRITER_H
#define OUTPUT_WRITER_H

#include "AllocationResult.h"
#include "Types.h"
#include <iosfwd>
#include <string>
#include <vector>

class OutputWriter {
public:
    static bool writeToFile(const std::string &path, const std::vector<Web> &webs, const AllocationResult &result);
    static void write(std::ostream &out, const std::vector<Web> &webs, const AllocationResult &result);

private:
    static void writeWebs(std::ostream &out, const std::vector<Web> &webs);
    static void writeAllocation(std::ostream &out, const std::vector<Web> &webs, const AllocationResult &result);
    static std::string formatWeb(const Web &web);
};

#endif
