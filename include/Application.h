#ifndef APPLICATION_H
#define APPLICATION_H

#include "Types.h"
#include <string>
#include <vector>

class Application {
public:
    Application();
    ~Application();

    void run();

    void loadLiveRanges(const std::string &path);
    void loadRegisters(const std::string &path);
    void runAllocation();
    bool exportResults(const std::string &path) const;
    void printResults() const;

    bool rangesLoaded() const { return rangesLoaded_; }
    bool registersLoaded() const { return registersLoaded_; }
    bool allocationAttempted() const { return allocationAttempted_; }
    bool allocationSucceeded() const { return allocationSucceeded_; }

    const std::vector<Web>& webs() const { return webs_; }
    const std::vector<std::string>& errors() const { return errors_; }

private:
    std::vector<Web> webs_;
    std::vector<std::string> errors_;
    bool rangesLoaded_ = false;
    bool registersLoaded_ = false;
    bool allocationAttempted_ = false;
    bool allocationSucceeded_ = false;
    int registerCount_ = 0;
    int algorithmParameter_ = -1;
    std::string algorithm_;
};

#endif
