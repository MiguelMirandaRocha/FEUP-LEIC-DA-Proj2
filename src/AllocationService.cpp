#include "AllocationService.h"
#include "BasicGraphColoring.h"
#include "FreeGraphColoring.h"
#include "InterferenceBuilder.h"
#include "SpillingGraphColoring.h"
#include "SplittingGraphColoring.h"
#include <map>
#include <set>

using namespace std;

AllocationResult AllocationService::allocate(vector<Web> &webs, const RegisterConfig &config) {
    vector<Web> originalWebs = webs;
    AllocationResult lastResult;

    for (int registerCount = 1; registerCount <= config.registerCount; ++registerCount) {
        vector<Web> candidateWebs = originalWebs;
        AllocationResult candidateResult = allocateWithRegisterCount(candidateWebs, config, registerCount);

        if (candidateResult.success) {
            webs = candidateWebs;
            clearColors(webs);
            applyRegisters(webs, candidateResult);
            return candidateResult;
        }

        lastResult = candidateResult;
    }

    webs = originalWebs;
    assignAllToMemory(webs, lastResult);
    lastResult.success = false;
    lastResult.messages.push_back("Warning: assignment to the provided number of registers was not possible.");
    return lastResult;
}

AllocationResult AllocationService::allocateWithRegisterCount(vector<Web> &webs, const RegisterConfig &config, int registerCount) {
    AllocationResult result;
    clearColors(webs);

    Graph<int> graph = InterferenceBuilder::build(webs);
    vector<string> errors;

    switch (config.algorithm) {
        case AlgorithmType::Basic:
            result.success = BasicGraphColoring::color(graph, registerCount, result.registerAssignments, errors);
            break;

        case AlgorithmType::Spilling:
            if (config.parameter < 0) {
                errors.push_back("Error: spilling requires a numeric parameter.");
            } else {
                result.success = SpillingGraphColoring::color(
                    graph, registerCount, config.parameter, result.registerAssignments, result.memoryWebs, errors
                );
            }
            break;

        case AlgorithmType::Splitting:
            if (config.parameter < 0) {
                errors.push_back("Error: splitting requires a numeric parameter.");
            } else {
                result.success = SplittingGraphColoring::color(
                    webs, registerCount, config.parameter, result.registerAssignments, errors
                );
            }
            break;

        case AlgorithmType::Free:
            result.success = FreeGraphColoring::color(graph, registerCount, result.registerAssignments, errors);
            break;

        default:
            errors.push_back("Error: unknown algorithm '" + algorithmTypeName(config.algorithm) + "'.");
            break;
    }

    result.messages = errors;
    return result;
}

void AllocationService::clearColors(vector<Web> &webs) {
    for (auto &web : webs) {
        web.color = -1;
    }
}

void AllocationService::applyRegisters(vector<Web> &webs, const AllocationResult &result) {
    for (auto &web : webs) {
        auto it = result.registerAssignments.find(web.id);
        if (it != result.registerAssignments.end()) {
            web.color = it->second;
        }
    }
}

void AllocationService::assignAllToMemory(const vector<Web> &webs, AllocationResult &result) {
    result.registerAssignments.clear();
    result.memoryWebs.clear();
    for (const auto &web : webs) {
        result.memoryWebs.insert(web.id);
    }
}
