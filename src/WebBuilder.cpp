#include "WebBuilder.h"
#include <algorithm>

using namespace std;

set<int> WebBuilder::getAllPoints(const LiveRange &lr) {
    set<int> pts;
    if (lr.start != -1) pts.insert(lr.start);
    for (int e : lr.ends) pts.insert(e);
    for (int m : lr.midpoints) pts.insert(m);
    return pts;
}


vector<Web> WebBuilder::build(const map<string, vector<LiveRange>> &perVar) {
    vector<Web> allWebs;
    int nextId = 0;

    for (const auto &[varName, ranges] : perVar) {
        vector<WebGroup> webGroups;

        for (const auto &frag : ranges) {
            set<int> fragPts = getAllPoints(frag);
            vector<int> intersectingGroups;

            for (size_t i = 0; i < webGroups.size(); ++i) {
                vector<int> common;
                set_intersection(fragPts.begin(), fragPts.end(), webGroups[i].allPoints.begin(), webGroups[i].allPoints.end(), back_inserter(common));
                
                if (!common.empty()) {
                    intersectingGroups.push_back(i);
                }
            }

            if (intersectingGroups.empty()) {
                webGroups.push_back({ {frag}, fragPts });
            } 
            
            else {
                int first = intersectingGroups[0];
                webGroups[first].fragments.push_back(frag);
                webGroups[first].allPoints.insert(fragPts.begin(), fragPts.end());

                for (size_t i = 1; i < intersectingGroups.size(); ++i) {
                    int other = intersectingGroups[i];

                    webGroups[first].fragments.insert(webGroups[first].fragments.end(), webGroups[other].fragments.begin(), webGroups[other].fragments.end());
                    webGroups[first].allPoints.insert(webGroups[other].allPoints.begin(), webGroups[other].allPoints.end());
                    
                    webGroups[other].fragments.clear(); 
                    webGroups[other].allPoints.clear();
                }
            }
        }

        for (auto &group : webGroups) {
            if (group.fragments.empty()) continue;
            Web w;
            w.varName = varName;
            w.ranges  = group.fragments;
            w.id      = nextId++;
            allWebs.push_back(w);
        }
    }

    return allWebs;
}