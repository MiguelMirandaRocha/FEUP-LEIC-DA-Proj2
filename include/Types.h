#ifndef TYPES_H
#define TYPES_H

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
    
    // -1=unassigned, else =register index
    int color  = -1; 
};

#endif
