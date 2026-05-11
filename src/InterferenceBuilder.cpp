#include "InterferenceBuilder.h"

using namespace std; 
set<int> InterferenceBuilder::liveLineSet(const Web &web) {
    set<int> lines;
    for (const auto &range : web.ranges) {
        if (range.start != -1) lines.insert(range.start);
        for (int end : range.ends) lines.insert(end);
        for (int midpoint : range.midpoints) lines.insert(midpoint);
    }
    return lines;
}

bool InterferenceBuilder::interferes(const Web &left, const Web &right) {
    auto leftLiveLines = liveLineSet(left);
    auto rightLiveLines = liveLineSet(right);

    set<int> sharedLines;
    for (int line : leftLiveLines)
        if (rightLiveLines.count(line)) sharedLines.insert(line);

    if (sharedLines.empty()) return false;

    set<int> leftEnds, leftStarts, rightEnds, rightStarts;
    for (const auto &range : left.ranges) {
        if (range.start != -1) leftStarts.insert(range.start);
        for (int end : range.ends) leftEnds.insert(end);
    }
    for (const auto &range : right.ranges) {
        if (range.start != -1) rightStarts.insert(range.start);
        for (int end : range.ends) rightEnds.insert(end);
    }

    for (int line : sharedLines) {
        bool isHandoff = (leftEnds.count(line) && rightStarts.count(line)) || (rightEnds.count(line) && leftStarts.count(line));
        if (!isHandoff) return true;
    }
    return false;
}

Graph<int> InterferenceBuilder::build(vector<Web> &webs) {
    Graph<int> graph;

    for (const auto &web : webs)
        graph.addVertex(web.id);

    for (size_t i = 0; i < webs.size(); ++i) {
        for (size_t j = i + 1; j < webs.size(); ++j) {
            if (interferes(webs[i], webs[j])) {
                graph.addEdge(webs[i].id, webs[j].id, 1.0);
                graph.addEdge(webs[j].id, webs[i].id, 1.0);
            }
        }
    }

    for (auto &web : webs) {
        auto vertex = graph.findVertex(web.id);
        if (vertex) web.degree = static_cast<int>(vertex->getAdj().size());
    }

    return graph;
}
