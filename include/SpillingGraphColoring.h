#ifndef SPILLING_GRAPH_COLORING_H
#define SPILLING_GRAPH_COLORING_H

#include "Graph.h"
#include <map>
#include <set>
#include <string>
#include <vector>

class SpillingGraphColoring {
public:
    static bool colorWithSpilling(const Graph<int> &graph, int numRegisters, int maxSpills,
                                  std::map<int, int> &allocation, std::set<int> &spilled,
                                  std::vector<std::string> &errors);

private:
    static Graph<int> withoutVertices(const Graph<int> &graph, const std::set<int> &excluded);
};

#endif
