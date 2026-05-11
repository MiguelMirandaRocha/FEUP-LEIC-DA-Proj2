#include "WebBuilder.h"
#include <algorithm>

using namespace std;

namespace {
struct WebGroup {
    vector<LiveRange> fragments;
    set<int> allPoints;
};
}

set<int> WebBuilder::getAllPoints(const LiveRange &range) {
    set<int> points;
    if (range.start != -1) points.insert(range.start);
    for (int end : range.ends) points.insert(end);
    for (int midpoint : range.midpoints) points.insert(midpoint);
    return points;
}


vector<Web> WebBuilder::build(const map<string, vector<LiveRange>> &rangesByVariable) {
    vector<Web> allWebs;
    int nextId = 0;

    for (const auto &[variableName, ranges] : rangesByVariable) {
        vector<WebGroup> webGroups;

        for (const auto &fragment : ranges) {
            set<int> fragmentPoints = getAllPoints(fragment);
            vector<int> intersectingGroups;

            for (size_t i = 0; i < webGroups.size(); ++i) {
                vector<int> commonPoints;
                set_intersection(fragmentPoints.begin(), fragmentPoints.end(), webGroups[i].allPoints.begin(), webGroups[i].allPoints.end(), back_inserter(commonPoints));
                
                if (!commonPoints.empty()) {
                    intersectingGroups.push_back(i);
                }
            }

            if (intersectingGroups.empty()) {
                webGroups.push_back({ {fragment}, fragmentPoints });
            } 
            
            else {
                int targetGroup = intersectingGroups[0];
                webGroups[targetGroup].fragments.push_back(fragment);
                webGroups[targetGroup].allPoints.insert(fragmentPoints.begin(), fragmentPoints.end());

                for (size_t i = 1; i < intersectingGroups.size(); ++i) {
                    int groupToMerge = intersectingGroups[i];

                    webGroups[targetGroup].fragments.insert(webGroups[targetGroup].fragments.end(), webGroups[groupToMerge].fragments.begin(), webGroups[groupToMerge].fragments.end());
                    webGroups[targetGroup].allPoints.insert(webGroups[groupToMerge].allPoints.begin(), webGroups[groupToMerge].allPoints.end());
                    
                    webGroups[groupToMerge].fragments.clear(); 
                    webGroups[groupToMerge].allPoints.clear();
                }
            }
        }

        for (auto &group : webGroups) {
            if (group.fragments.empty()) continue;
            Web web;
            web.varName = variableName;
            web.ranges  = group.fragments;
            web.id      = nextId++;
            allWebs.push_back(web);
        }
    }

    return allWebs;
}
