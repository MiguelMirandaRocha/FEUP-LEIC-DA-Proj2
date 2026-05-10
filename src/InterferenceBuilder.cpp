#include "InterferenceBuilder.h"

using namespace std; 
set<int> InterferenceBuilder::liveLineSet(const Web &w) {
    set<int> lines;
    for (const auto &r : w.ranges) {
        if (r.start != -1) lines.insert(r.start);
        for (int e : r.ends) lines.insert(e);
        for (int m : r.midpoints) lines.insert(m);
    }
    return lines;
}

bool InterferenceBuilder::interferes(const Web &a, const Web &b) {
    auto sA = liveLineSet(a);
    auto sB = liveLineSet(b);

    set<int> shared;
    for (int ln : sA)
        if (sB.count(ln)) shared.insert(ln);

    if (shared.empty()) return false;

    set<int> aEnds, aStarts, bEnds, bStarts;
    for (const auto &r : a.ranges) {
        if (r.start != -1) aStarts.insert(r.start);
        for (int e : r.ends) aEnds.insert(e);
    }
    for (const auto &r : b.ranges) {
        if (r.start != -1) bStarts.insert(r.start);
        for (int e : r.ends) bEnds.insert(e);
    }

    for (int ln : shared) {
        bool isHandoff = (aEnds.count(ln) && bStarts.count(ln)) || (bEnds.count(ln) && aStarts.count(ln));
        if (!isHandoff) return true;
    }
    return false;
}

Graph<int> InterferenceBuilder::build(vector<Web> &webs) {
    Graph<int> graph;

    for (const auto &w : webs)
        graph.addVertex(w.id);

    for (size_t i = 0; i < webs.size(); ++i) {
        for (size_t j = i + 1; j < webs.size(); ++j) {
            if (interferes(webs[i], webs[j])) {
                graph.addEdge(webs[i].id, webs[j].id, 1.0);
                graph.addEdge(webs[j].id, webs[i].id, 1.0);
            }
        }
    }

    for (auto &w : webs) {
        auto v = graph.findVertex(w.id);
        if (v) w.degree = static_cast<int>(v->getAdj().size());
    }

    return graph;
}
