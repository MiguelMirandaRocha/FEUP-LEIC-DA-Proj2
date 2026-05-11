#ifndef ALLOCATION_SERVICE_H
#define ALLOCATION_SERVICE_H

#include "AllocationResult.h"
#include "RegisterConfig.h"
#include "Types.h"
#include <vector>

class AllocationService {
public:
    static AllocationResult allocate(std::vector<Web> &webs, const RegisterConfig &config);

private:
    static AllocationResult allocateWithRegisterCount(std::vector<Web> &webs, const RegisterConfig &config, int registerCount);
    static void clearColors(std::vector<Web> &webs);
    static void applyRegisters(std::vector<Web> &webs, const AllocationResult &result);
    static void assignAllToMemory(const std::vector<Web> &webs, AllocationResult &result);
};

#endif
