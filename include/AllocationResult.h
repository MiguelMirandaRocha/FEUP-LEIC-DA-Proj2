#ifndef ALLOCATION_RESULT_H
#define ALLOCATION_RESULT_H

#include <map>
#include <set>
#include <string>
#include <vector>

struct AllocationResult {
    bool success = false;
    std::map<int, int> registerAssignments;
    std::set<int> memoryWebs;
    std::vector<std::string> messages;
};

#endif
