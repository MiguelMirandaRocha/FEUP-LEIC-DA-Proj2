#include "BasicGraphColoring.h"
#include "GraphColoringUtils.h"
#include <unordered_set>
#include <stack>

using namespace std;

bool BasicGraphColoring::basicColoring(const Graph<int>& graph, int numRegisters, map<int, int>& allocation, vector<string>& errors) {
    allocation.clear();
    int numNodes = graph.getNumVertex();
    if (numNodes == 0) { return true; }

    map<int, int> currentDegrees;
    unordered_set<int> removedNodes;
    stack<int> coloringStack;

    for (auto v : graph.getVertexSet()) {
        currentDegrees[v->getInfo()] = v->getAdj().size();
    }

    while (removedNodes.size() < (size_t)numNodes) {
        bool removedAny = false;

        for (auto v : graph.getVertexSet()) {
            int id = v->getInfo();
            if (removedNodes.find(id) != removedNodes.end()) { continue; }
            if (currentDegrees[id] >= numRegisters) { continue; }

            removedNodes.insert(id);
            coloringStack.push(id);
            removedAny = true;

            for (auto edge : v->getAdj()) {
                int neighborId = edge->getDest()->getInfo();
                if (removedNodes.find(neighborId) == removedNodes.end()) {
                    currentDegrees[neighborId]--;
                }
            }
        }

        if (!removedAny) {
            errors.push_back("Basic allocation failed: graph cannot be colored with " + to_string(numRegisters) + " registers.");
            return false;
        }
    }

    return GraphColoringUtils::colorStack(graph, coloringStack, numRegisters, allocation, errors);
}
