#include "Application.h"
#include <iostream>
#include <string>

static void runBatch(int argc, char *argv[], Application &app) {
    if (argc < 4) {
        std::cerr << "Usage: " << argv[0] << " -b <ranges_file> <registers_file> [output_file]\n";
        return;
    }

    app.loadLiveRanges(argv[2]);
    if (!app.errors().empty()) {
        for (const auto &e : app.errors()) std::cerr << e << "\n";
        return;
    }
    app.loadRegisters(argv[3]);
    if (!app.errors().empty()) {
        for (const auto &e : app.errors()) std::cerr << e << "\n";
        return;
    }

    app.runAllocation();

    if (argc >= 5) app.exportResults(argv[4]);
    else           app.printResults();
}

int main(int argc, char *argv[]) {
    Application app;

    if (argc >= 2 && std::string(argv[1]) == "-b")
        runBatch(argc, argv, app);
    else
        app.run();

    return 0;
}
