#ifndef APPLICATION_H
#define APPLICATION_H

#include "AllocationResult.h"
#include "RegisterConfig.h"
#include "Types.h"
#include <string>
#include <vector>

/// @brief Top-level controller: coordinates file loading, allocation, and output for interactive and batch modes.
class Application {
public:
    Application();
    ~Application();

    /// @brief Starts the interactive menu loop.
    void run();

    /// @brief Parses the ranges file and builds webs. Errors are stored in errors().
    /// @param path Path to the live-ranges input file.
    void loadLiveRanges(const std::string &path);

    /// @brief Parses the registers file into RegisterConfig. Errors are stored in errors().
    /// @param path Path to the registers input file.
    void loadRegisters(const std::string &path);

    /// @brief Runs register allocation with the current webs and config.
    void runAllocation();

    /// @brief Writes the allocation result to a file. Bare filenames are written under datasets/output/.
    /// @param path Output file path.
    /// @return True if the file was written successfully.
    bool exportResults(const std::string &path) const;

    /// @brief Prints the allocation result to standard output.
    void printResults() const;

    /// @return True if a ranges file has been successfully loaded.
    bool rangesLoaded() const { return rangesLoaded_; }
    /// @return True if a registers file has been successfully loaded.
    bool registersLoaded() const { return registersLoaded_; }
    /// @return True if allocation has been attempted since the last load.
    bool allocationAttempted() const { return allocationAttempted_; }
    /// @return True if the last allocation attempt succeeded.
    bool allocationSucceeded() const { return allocationSucceeded_; }

    /// @return The current set of webs built from the loaded ranges file.
    const std::vector<Web>& webs() const { return webs_; }
    /// @return Errors from the most recent load or allocation operation.
    const std::vector<std::string>& errors() const { return errors_; }

private:
    std::vector<Web> webs_;
    std::vector<std::string> errors_;
    RegisterConfig registerConfig_;
    AllocationResult allocationResult_;
    std::string rangesPath_;
    std::string registersPath_;
    bool rangesLoaded_ = false;
    bool registersLoaded_ = false;
    bool allocationAttempted_ = false;
    bool allocationSucceeded_ = false;
};

#endif
