#ifndef FREE_GRAPH_COLORING_H
#define FREE_GRAPH_COLORING_H

#include "Graph.h"
#include <map>
#include <string>
#include <vector>

/// @brief DSATUR-style greedy coloring: always colors the vertex with the most distinct neighbor colors first.
/// @note Complexity: O(V²).
class FreeGraphColoring {
public:
    /// @brief Colors the graph with numRegisters colors.
    /// @param graph The interference graph to color.
    /// @param numRegisters Number of colors available.
    /// @param allocation Output map from web id to register index.
    /// @param errors Output vector for error messages.
    /// @return False if any vertex cannot be colored.
    static bool color(const Graph<int> &graph, int numRegisters, std::map<int, int> &allocation,
                      std::vector<std::string> &errors);
};

#endif
