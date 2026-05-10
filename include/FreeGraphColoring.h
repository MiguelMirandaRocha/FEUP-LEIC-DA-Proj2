#ifndef FREE_GRAPH_COLORING_H
#define FREE_GRAPH_COLORING_H

#include "Graph.h"
#include <map>
#include <string>
#include <vector>

class FreeGraphColoring {
public:
    static bool color(const Graph<int> &graph, int numRegisters, std::map<int, int> &allocation,
                      std::vector<std::string> &errors);
};

#endif
