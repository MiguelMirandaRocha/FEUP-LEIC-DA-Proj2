#ifndef SPILLING_GRAPH_COLORING_H
#define SPILLING_GRAPH_COLORING_H

#include "Graph.h"
#include <map>
#include <set>
#include <string>
#include <vector>

/// @brief Coloring with web spilling: removes high-degree webs to memory until the graph becomes colorable.
class SpillingGraphColoring {
public:
    /// @brief Colors the graph, spilling up to maxSpills high-degree webs to memory.
    /// @param graph The interference graph to color.
    /// @param numRegisters Number of colors available.
    /// @param maxSpills Maximum number of webs that may be spilled.
    /// @param allocation Output map from web id to register index.
    /// @param spilled Output set of web ids assigned to memory.
    /// @param errors Output vector for error messages.
    /// @return False if still infeasible after reaching the spill limit.
    static bool color(const Graph<int> &graph, int numRegisters, int maxSpills,
                      std::map<int, int> &allocation, std::set<int> &spilled,
                      std::vector<std::string> &errors);

private:
    /// @brief Returns a copy of the graph with the specified vertices and their incident edges removed.
    /// @param graph The original interference graph.
    /// @param excluded Set of web ids to remove.
    /// @return New graph without the excluded vertices.
    static Graph<int> withoutVertices(const Graph<int> &graph, const std::set<int> &excluded);
};

#endif
