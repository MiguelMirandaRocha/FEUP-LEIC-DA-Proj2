#ifndef WEB_BUILDER_H
#define WEB_BUILDER_H

#include <map>
#include <set>
#include <string>
#include <vector>
#include "Types.h"

class WebBuilder {
public:
    static std::vector<Web> build(const std::map<std::string, std::vector<LiveRange>> &rangesByVariable);

private:
    static std::set<int> getAllPoints(const LiveRange &range);
};

#endif
