#ifndef REGISTER_CONFIG_H
#define REGISTER_CONFIG_H

#include <string>

/// @brief Allocation algorithm selected in the registers input file.
enum class AlgorithmType {
    Basic,    ///< Simplification-stack coloring; fails if any node cannot be simplified.
    Spilling, ///< Removes high-degree webs to memory before coloring the reduced graph.
    Splitting,///< Splits multi-fragment webs into smaller webs before retrying coloring.
    Free,     ///< DSATUR-style greedy heuristic.
    Unknown   ///< Unrecognised algorithm string.
};

/// @brief Parsed contents of the registers input file.
struct RegisterConfig {
    int registerCount = 0;                            ///< Maximum number of physical registers available.
    AlgorithmType algorithm = AlgorithmType::Unknown; ///< Selected allocation algorithm.
    int parameter = -1;                               ///< Optional numeric parameter (max spills or max splits).
};

/// @brief Converts an algorithm name string to AlgorithmType.
/// @param name Lowercase algorithm name from the input file.
/// @return Corresponding AlgorithmType, or AlgorithmType::Unknown if unrecognised.
inline AlgorithmType parseAlgorithmType(const std::string &name) {
    if (name == "basic") return AlgorithmType::Basic;
    if (name == "spilling") return AlgorithmType::Spilling;
    if (name == "splitting") return AlgorithmType::Splitting;
    if (name == "free") return AlgorithmType::Free;
    return AlgorithmType::Unknown;
}

/// @brief Converts an AlgorithmType to its lowercase string name.
/// @param algorithm The algorithm type to convert.
/// @return String representation of the algorithm.
inline std::string algorithmTypeName(AlgorithmType algorithm) {
    switch (algorithm) {
        case AlgorithmType::Basic: return "basic";
        case AlgorithmType::Spilling: return "spilling";
        case AlgorithmType::Splitting: return "splitting";
        case AlgorithmType::Free: return "free";
        default: return "unknown";
    }
}

#endif
