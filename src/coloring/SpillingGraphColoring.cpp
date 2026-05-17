#include "coloring/SpillingGraphColoring.h"
#include "coloring/BasicGraphColoring.h"
#include <algorithm>

using namespace std;

bool SpillingGraphColoring::color(const Graph<int> &graph, int numRegisters, int maxSpills,
                                  map<int, int> &allocation, set<int> &spilled,
                                  vector<string> &errors) {
    allocation.clear();
    spilled.clear();

    if (BasicGraphColoring::color(graph, numRegisters, allocation, errors)) {
        return true;
    }

    allocation.clear();
    errors.clear();

    vector<pair<int, int>> byDegree;
    for (auto vertex : graph.getVertexSet()) {
        byDegree.push_back({static_cast<int>(vertex->getAdj().size()), vertex->getInfo()});
    }

    sort(byDegree.begin(), byDegree.end(), [](const auto &a, const auto &b) {
        if (a.first != b.first) return a.first > b.first;
        return a.second < b.second;
    });

    for (int i = 0; i < maxSpills && i < static_cast<int>(byDegree.size()); ++i) {
        spilled.insert(byDegree[i].second);
        Graph<int> reduced = withoutVertices(graph, spilled);

        allocation.clear();
        errors.clear();
        if (BasicGraphColoring::color(reduced, numRegisters, allocation, errors)) {
            return true;
        }
    }

    allocation.clear();
    errors.push_back("Spilling could not color the graph within the configured spill limit.");
    return false;
}

Graph<int> SpillingGraphColoring::withoutVertices(const Graph<int> &graph, const set<int> &excluded) {
    Graph<int> reduced;

    for (auto vertex : graph.getVertexSet()) {
        int id = vertex->getInfo();
        if (!excluded.count(id)) {
            reduced.addVertex(id);
        }
    }

    for (auto vertex : graph.getVertexSet()) {
        int source = vertex->getInfo();
        if (excluded.count(source)) continue;

        for (auto edge : vertex->getAdj()) {
            int dest = edge->getDest()->getInfo();
            if (!excluded.count(dest)) {
                reduced.addEdge(source, dest, edge->getWeight());
            }
        }
    }

    return reduced;
}
