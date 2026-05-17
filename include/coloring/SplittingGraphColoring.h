#ifndef SPLITTING_GRAPH_COLORING_H
#define SPLITTING_GRAPH_COLORING_H

#include "Types.h"
#include <map>
#include <string>
#include <vector>

/// @brief Coloring with web splitting: divides high-degree multi-fragment webs to reduce interference, then retries.
class SplittingGraphColoring {
public:
    /// @brief Colors webs, splitting high-degree multi-fragment webs up to maxSplits times.
    /// @param webs Webs to color; may be modified by splitting.
    /// @param numRegisters Number of colors available.
    /// @param maxSplits Maximum number of split operations.
    /// @param allocation Output map from web id to register index.
    /// @param errors Output vector for error messages.
    /// @return False if still infeasible after reaching the split limit.
    static bool color(std::vector<Web> &webs, int numRegisters, int maxSplits,
                      std::map<int, int> &allocation, std::vector<std::string> &errors);

private:
    /// @brief Finds the highest-degree multi-fragment web and splits it into two smaller webs.
    /// @param webs Web list to modify in place.
    /// @return False if no splittable web was found.
    static bool splitHighestDegreeWeb(std::vector<Web> &webs);

    /// @brief Reassigns sequential integer ids to all webs after a split.
    /// @param webs Web list to update in place.
    static void reassignIds(std::vector<Web> &webs);
};

#endif
