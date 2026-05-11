#ifndef INTERFERENCEBUILDER_H
#define INTERFERENCEBUILDER_H
#include <set>
#include <vector>
#include "Graph.h"
#include "Types.h"

/// @brief Builds the web interference graph. Adds an edge between two webs if they are live at the same program point
/// (def+use at the same line does not count).
/// @note Complexity: O(V²·P) where V = number of webs, P = max program points per web.
class InterferenceBuilder {
public:
    /// @brief Returns the interference graph; updates web degree fields in place.
    /// @param webs Webs to process; their degree fields are updated.
    /// @return Undirected Graph<int> where each vertex label is a web id.
    static Graph<int> build(std::vector<Web> &webs);

private:
    /// @brief Returns the set of all line numbers where the web is live.
    /// @param web The web to analyze.
    /// @return Set of unique live line numbers.
    static std::set<int> liveLineSet(const Web &web);

    /// @brief Determines whether two webs interfere and cannot share a register.
    /// @param left First web.
    /// @param right Second web.
    /// @return True if the webs overlap in their live ranges (accounting for def/use boundary rule).
    static bool interferes(const Web &left, const Web &right);
};

#endif
