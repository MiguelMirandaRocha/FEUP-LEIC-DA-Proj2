#ifndef BASICGRAPHCOLORING_H
#define BASICGRAPHCOLORING_H

#include "Graph.h"
#include <map>
#include <vector>
#include <string>

class BasicGraphColoring {
public:
    static bool color(const Graph<int>& graph, int numRegisters, std::map<int, int>& allocation, std::vector<std::string>& errors);
};

#endif
