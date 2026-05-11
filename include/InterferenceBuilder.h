#ifndef INTERFERENCEBUILDER_H
#define INTERFERENCEBUILDER_H
#include <set>
#include <vector>
#include "Graph.h"
#include "Types.h"

class InterferenceBuilder {
public:
    static Graph<int> build(std::vector<Web> &webs);

private:
    static std::set<int> liveLineSet(const Web &web);
    static bool interferes(const Web &left, const Web &right);
};

#endif
