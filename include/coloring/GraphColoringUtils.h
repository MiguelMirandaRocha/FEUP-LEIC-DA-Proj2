#ifndef GRAPHCOLORINGUTILS_H
#define GRAPHCOLORINGUTILS_H

#include "Graph.h"
#include <map>
#include <stack>
#include <vector>
#include <string>

/// @brief Shared coloring helpers used by multiple graph coloring algorithms.
class GraphColoringUtils {
public:
    /// @brief Pops vertices from the stack and greedily assigns the first available color not used by neighbors.
    /// @param graph The full interference graph (used for neighbor lookups).
    /// @param coloringStack Stack of web ids to color, in pop order.
    /// @param numRegisters Number of colors available.
    /// @param allocation Output map from web id to register index.
    /// @param errors Output vector for error messages.
    /// @return False if any vertex has no available color.
    static bool colorStack(const Graph<int>& graph, std::stack<int>& coloringStack, int numRegisters, std::map<int, int>& allocation, std::vector<std::string>& errors);
};

#endif
