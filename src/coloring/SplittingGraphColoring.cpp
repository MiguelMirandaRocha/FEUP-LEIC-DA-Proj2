#include "coloring/SplittingGraphColoring.h"
#include "coloring/BasicGraphColoring.h"
#include "InterferenceBuilder.h"

using namespace std;

bool SplittingGraphColoring::color(vector<Web> &webs, int numRegisters, int maxSplits,
                                   map<int, int> &allocation, vector<string> &errors) {
    Graph<int> graph = InterferenceBuilder::build(webs);
    vector<Web> original = webs;

    allocation.clear();
    if (BasicGraphColoring::color(graph, numRegisters, allocation, errors)) {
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
        if (BasicGraphColoring::color(candidateGraph, numRegisters, allocation, errors)) {
            webs = candidate;
            return true;
        }
    }

    webs = original;
    allocation.clear();
    errors.push_back("Splitting could not color the graph within the configured split limit.");
    return false;
}

bool SplittingGraphColoring::splitHighestDegreeWeb(vector<Web> &webs) {
    int bestIdx = -1;
    for (int i = 0; i < (int)webs.size(); ++i) {
        if (webs[i].ranges.size() <= 1) continue;
        if (bestIdx == -1) {
            bestIdx = i;
            continue;
        }
        const Web &best = webs[bestIdx];
        const Web &curr = webs[i];
        if (curr.degree > best.degree || (curr.degree == best.degree && curr.id < best.id))
            bestIdx = i;
    }

    if (bestIdx == -1) return false;

    Web source = webs[bestIdx];
    size_t insertPos = (size_t)bestIdx;
    webs.erase(webs.begin() + bestIdx);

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
