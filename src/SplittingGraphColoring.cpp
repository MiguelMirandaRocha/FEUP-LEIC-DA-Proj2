#include "SplittingGraphColoring.h"
#include "BasicGraphColoring.h"
#include "InterferenceBuilder.h"
#include <algorithm>

using namespace std;

bool SplittingGraphColoring::colorWithSplitting(vector<Web> &webs, int numRegisters, int maxSplits,
                                                map<int, int> &allocation, vector<string> &errors) {
    Graph<int> graph = InterferenceBuilder::build(webs);
    vector<Web> original = webs;

    allocation.clear();
    if (BasicGraphColoring::basicColoring(graph, numRegisters, allocation, errors)) {
        return true;
    }

    vector<Web> candidate = original;
    allocation.clear();
    errors.clear();

    for (int splitCount = 0; splitCount < maxSplits; ++splitCount) {
        if (!splitHighestDegreeWeb(candidate)) {
            break;
        }

        reassignIds(candidate);
        Graph<int> candidateGraph = InterferenceBuilder::build(candidate);

        allocation.clear();
        errors.clear();
        if (BasicGraphColoring::basicColoring(candidateGraph, numRegisters, allocation, errors)) {
            webs = candidate;
            return true;
        }
    }

    webs = original;
    allocation.clear();
    errors.push_back("Warning: splitting could not color the graph within the configured split limit.");
    return false;
}

bool SplittingGraphColoring::splitHighestDegreeWeb(vector<Web> &webs) {
    auto best = max_element(webs.begin(), webs.end(), [](const Web &a, const Web &b) {
        bool aSplittable = a.ranges.size() > 1;
        bool bSplittable = b.ranges.size() > 1;
        if (aSplittable != bSplittable) return !aSplittable;
        if (a.degree != b.degree) return a.degree < b.degree;
        return a.id > b.id;
    });

    if (best == webs.end() || best->ranges.size() <= 1) {
        return false;
    }

    Web source = *best;
    size_t insertPos = static_cast<size_t>(distance(webs.begin(), best));
    webs.erase(best);

    vector<Web> pieces;
    for (const auto &range : source.ranges) {
        Web piece;
        piece.id = -1;
        piece.varName = source.varName;
        piece.ranges.push_back(range);
        piece.color = -1;
        pieces.push_back(piece);
    }

    webs.insert(webs.begin() + insertPos, pieces.begin(), pieces.end());
    return true;
}

void SplittingGraphColoring::reassignIds(vector<Web> &webs) {
    for (size_t i = 0; i < webs.size(); ++i) {
        webs[i].id = static_cast<int>(i);
        webs[i].color = -1;
    }
}
