#include "GraphColoringUtils.h"
#include <unordered_set>

using namespace std;

bool GraphColoringUtils::colorStack(const Graph<int>& graph, stack<int>& coloringStack, int numRegisters, map<int, int>& allocation, vector<string>& errors) {
    while (!coloringStack.empty()) {
        int id = coloringStack.top();
        coloringStack.pop();

        Vertex<int>* v = graph.findVertex(id);
        unordered_set<int> usedColors;

        for (auto edge : v->getAdj()) {
            int neighborId = edge->getDest()->getInfo();
            if (allocation.find(neighborId) != allocation.end()) {
                usedColors.insert(allocation[neighborId]);
            }
        }

        int assignedColor = -1;
        for (int c = 0; c < numRegisters; ++c) {
            if (usedColors.find(c) == usedColors.end()) {
                assignedColor = c;
                break;
            }
        }

        if (assignedColor == -1) {
            errors.push_back("No register available for web " + to_string(id));
            return false;
        }

        allocation[id] = assignedColor;
    }
    return true;
}
