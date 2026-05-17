#ifndef OUTPUT_WRITER_H
#define OUTPUT_WRITER_H

#include "AllocationResult.h"
#include "Types.h"
#include <iosfwd>
#include <string>
#include <vector>

/// @brief Serialises webs and allocation results to the project output format.
class OutputWriter {
public:
    /// @brief Writes the allocation result to a file.
    /// @param path Destination file path.
    /// @param webs Webs to list in the output.
    /// @param result Allocation result containing register and memory assignments.
    /// @return False if the file cannot be opened.
    static bool writeToFile(const std::string &path, const std::vector<Web> &webs, const AllocationResult &result);

    /// @brief Writes the allocation result to any output stream.
    /// @param out Destination stream.
    /// @param webs Webs to list in the output.
    /// @param result Allocation result containing register and memory assignments.
    static void write(std::ostream &out, const std::vector<Web> &webs, const AllocationResult &result);

private:
    /// @brief Writes the webs section of the output.
    /// @param out Destination stream.
    /// @param webs Webs to write.
    static void writeWebs(std::ostream &out, const std::vector<Web> &webs);

    /// @brief Writes the register assignment section of the output.
    /// @param out Destination stream.
    /// @param webs Webs used to resolve memory assignments.
    /// @param result Allocation result containing register and memory assignments.
    static void writeAllocation(std::ostream &out, const std::vector<Web> &webs, const AllocationResult &result);

    /// @brief Serialises the program points of a web into the output token format.
    /// @param web Web to format.
    /// @return String of comma-separated tokens (e.g. "1+,2,3-").
    static std::string formatWeb(const Web &web);
};

#endif
