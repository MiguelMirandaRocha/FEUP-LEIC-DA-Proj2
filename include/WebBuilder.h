#ifndef WEB_BUILDER_H
#define WEB_BUILDER_H

#include <map>
#include <string>
#include <vector>
#include "Types.h"

/// @brief Merges overlapping LiveRange fragments of the same variable into Web objects.
/// @note Complexity: O(F²·P) per variable, where F = number of fragments, P = max program points per fragment.
class WebBuilder {
public:
    /// @brief Builds webs from parsed fragments grouped by variable name.
    /// @param rangesByVariable Map from variable name to its list of LiveRange fragments.
    /// @return Vector of merged Web objects with assigned ids.
    static std::vector<Web> build(const std::map<std::string, std::vector<LiveRange>> &rangesByVariable);
};

#endif
