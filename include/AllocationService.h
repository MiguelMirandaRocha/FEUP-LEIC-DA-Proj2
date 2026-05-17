#ifndef ALLOCATION_SERVICE_H
#define ALLOCATION_SERVICE_H

#include "AllocationResult.h"
#include "RegisterConfig.h"
#include "Types.h"
#include <vector>

/// @brief Orchestrates register allocation: builds the interference graph and dispatches to the selected algorithm.
/// Tries register counts 1..K, returning the first successful coloring. Complexity depends on the selected algorithm.
class AllocationService {
public:
    /// @brief Runs allocation on webs using config; updates web color fields on success.
    /// @param webs Webs to allocate; color fields are updated in place on success.
    /// @param config Register count and algorithm selection.
    /// @return AllocationResult with assignments and success flag.
    static AllocationResult allocate(std::vector<Web> &webs, const RegisterConfig &config);

private:
    /// @brief Runs one allocation attempt with a fixed register count.
    /// @param webs Webs to allocate.
    /// @param config Algorithm selection and parameters.
    /// @param registerCount Exact number of registers to attempt.
    /// @return AllocationResult for this attempt.
    static AllocationResult allocateWithRegisterCount(std::vector<Web> &webs, const RegisterConfig &config, int registerCount);

    /// @brief Resets the color field of all webs to -1.
    /// @param webs Webs to clear.
    static void clearColors(std::vector<Web> &webs);

    /// @brief Applies register assignments from a result back to the web color fields.
    /// @param webs Webs to update.
    /// @param result Result containing the register assignments.
    static void applyRegisters(std::vector<Web> &webs, const AllocationResult &result);

    /// @brief Marks all webs as memory-assigned in result and sets success to false.
    /// @param webs Webs to assign to memory.
    /// @param result Result to populate.
    static void assignAllToMemory(const std::vector<Web> &webs, AllocationResult &result);
};

#endif
