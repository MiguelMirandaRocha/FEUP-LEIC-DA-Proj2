#include "FreeGraphColoring.h"
#include <set>
#include <unordered_map>
#include <unordered_set>

using namespace std;

bool FreeGraphColoring::color(const Graph<int> &graph, int numRegisters, map<int, int> &allocation,
                              vector<string> &errors) {
    allocation.clear();
    errors.clear();

    unordered_map<int, unordered_set<int>> neighbors;
    unordered_map<int, int> degree;
    set<int> uncolored;

    for (auto vertex : graph.getVertexSet()) {
        int id = vertex->getInfo();
        uncolored.insert(id);
        for (auto edge : vertex->getAdj()) {
            neighbors[id].insert(edge->getDest()->getInfo());
        }
        degree[id] = static_cast<int>(neighbors[id].size());
    }

    while (!uncolored.empty()) {
        int selected = -1;
        int bestSaturation = -1;
        int bestDegree = -1;

        for (int id : uncolored) {
            unordered_set<int> adjacentColors;
            for (int neighbor : neighbors[id]) {
                auto it = allocation.find(neighbor);
                if (it != allocation.end()) {
                    adjacentColors.insert(it->second);
                }
            }

            int saturation = static_cast<int>(adjacentColors.size());
            if (saturation > bestSaturation || (saturation == bestSaturation && degree[id] > bestDegree)) {
                selected = id;
                bestSaturation = saturation;
                bestDegree = degree[id];
            }
        }

        unordered_set<int> usedColors;
        for (int neighbor : neighbors[selected]) {
            auto it = allocation.find(neighbor);
            if (it != allocation.end()) {
                usedColors.insert(it->second);
            }
        }

        int color = -1;
        for (int c = 0; c < numRegisters; ++c) {
            if (!usedColors.count(c)) {
                color = c;
                break;
            }
        }

        if (color == -1) {
            errors.push_back("Warning: free coloring could not color the graph with the provided registers.");
            allocation.clear();
            return false;
        }

        allocation[selected] = color;
        uncolored.erase(selected);
    }

    return true;
}
