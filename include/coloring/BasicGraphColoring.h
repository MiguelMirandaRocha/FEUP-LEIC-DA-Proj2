#ifndef BASICGRAPHCOLORING_H
#define BASICGRAPHCOLORING_H

#include "Graph.h"
#include <map>
#include <vector>
#include <string>

/// @brief Chaitin simplification coloring: pushes low-degree vertices onto a stack, then greedily assigns colors.
/// Fails if any vertex cannot be simplified.
/// @note Complexity: O(V+E).
class BasicGraphColoring {
public:
    /// @brief Colors the graph with numRegisters colors.
    /// @param graph The interference graph to color.
    /// @param numRegisters Number of colors available.
    /// @param allocation Output map from web id to register index.
    /// @param errors Output vector for error messages.
    /// @return False if coloring is infeasible.
    static bool color(const Graph<int>& graph, int numRegisters, std::map<int, int>& allocation, std::vector<std::string>& errors);
};

#endif
