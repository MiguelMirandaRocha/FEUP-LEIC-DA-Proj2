#ifndef REGISTER_CONFIG_H
#define REGISTER_CONFIG_H

#include <string>

enum class AlgorithmType {
    Basic,
    Spilling,
    Splitting,
    Free,
    Unknown
};

struct RegisterConfig {
    int registerCount = 0;
    AlgorithmType algorithm = AlgorithmType::Unknown;
    int parameter = -1;
};

inline AlgorithmType parseAlgorithmType(const std::string &name) {
    if (name == "basic") return AlgorithmType::Basic;
    if (name == "spilling") return AlgorithmType::Spilling;
    if (name == "splitting") return AlgorithmType::Splitting;
    if (name == "free") return AlgorithmType::Free;
    return AlgorithmType::Unknown;
}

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
