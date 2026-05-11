#ifndef TYPES_H
#define TYPES_H

#include <set>
#include <string>
#include <vector>

/// @brief One parsed live-range fragment for a variable.
struct LiveRange {
    int start = -1;             ///< Program point where the value is defined (`N+`), or -1 if absent.
    std::vector<int> ends;      ///< Program points where the value is last used (`N-`).
    std::vector<int> midpoints; ///< Program points where the value is live-through (plain `N`).
};

/// @brief A merged live web: the union of overlapping LiveRange fragments for one variable.
struct Web {
    int id;                        ///< Unique integer identifier, used as the vertex label in the interference graph.
    std::string varName;           ///< Name of the source variable.
    std::vector<LiveRange> ranges; ///< Live-range fragments that were merged into this web.
    int degree = 0;                ///< Current degree in the interference graph (updated by coloring algorithms).
    int color  = -1;               ///< Assigned register index, or -1 if uncolored.
};

/// @brief Returns the set of all program points covered by a LiveRange fragment.
/// @param range The live-range fragment to query.
/// @return Set containing start, midpoints, and end points.
inline std::set<int> livePoints(const LiveRange &range) {
    std::set<int> pts;
    if (range.start != -1) pts.insert(range.start);
    for (int e : range.ends) pts.insert(e);
    for (int m : range.midpoints) pts.insert(m);
    return pts;
}

#endif
