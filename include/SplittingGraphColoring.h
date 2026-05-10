#ifndef SPLITTING_GRAPH_COLORING_H
#define SPLITTING_GRAPH_COLORING_H

#include "Types.h"
#include <map>
#include <string>
#include <vector>

class SplittingGraphColoring {
public:
    static bool colorWithSplitting(std::vector<Web> &webs, int numRegisters, int maxSplits,
                                   std::map<int, int> &allocation, std::vector<std::string> &errors);

private:
    static bool splitHighestDegreeWeb(std::vector<Web> &webs);
    static void reassignIds(std::vector<Web> &webs);
};

#endif
