#ifndef ALLOCATION_RESULT_H
#define ALLOCATION_RESULT_H

#include <map>
#include <set>
#include <string>
#include <vector>

/// @brief Result returned by AllocationService after a coloring attempt.
struct AllocationResult {
    bool success = false;                   ///< True if at least one valid coloring was found.
    std::map<int, int> registerAssignments; ///< Maps web id to assigned register index.
    std::set<int> memoryWebs;              ///< Web ids intentionally assigned to memory (spilled).
    std::vector<std::string> messages;     ///< Warnings or error messages to report to the user.
};

#endif
