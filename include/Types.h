#ifndef TYPES_H
#define TYPES_H

#include <string>
#include <vector>
#include <set>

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
    
    // -1=unassigned, else =register index
    int color  = -1; 
};

struct WebGroup {
    std::vector<LiveRange> fragments;
    std::set<int> allPoints;
};

#endif