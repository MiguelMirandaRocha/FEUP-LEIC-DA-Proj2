#ifndef TYPES_H
#define TYPES_H

#include <set>
#include <string>
#include <vector>

struct LiveRange {
    int start = -1;
    std::vector<int> ends;
    std::vector<int> midpoints;
};

struct Web {
    int id;
    std::string varName;
    std::vector<LiveRange> ranges;
    int degree = 0;
    int color  = -1;
};

inline std::set<int> livePoints(const LiveRange &range) {
    std::set<int> pts;
    if (range.start != -1) pts.insert(range.start);
    for (int e : range.ends) pts.insert(e);
    for (int m : range.midpoints) pts.insert(m);
    return pts;
}

#endif
