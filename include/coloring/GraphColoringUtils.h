#ifndef GRAPHCOLORINGUTILS_H
#define GRAPHCOLORINGUTILS_H

#include "Graph.h"
#include <map>
#include <stack>
#include <vector>
#include <string>

class GraphColoringUtils {
public:
    static bool colorStack(const Graph<int>& graph, std::stack<int>& coloringStack, int numRegisters, std::map<int, int>& allocation, std::vector<std::string>& errors);
};

#endif
