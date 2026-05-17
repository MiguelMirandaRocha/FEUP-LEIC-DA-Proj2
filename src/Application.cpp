#include "Application.h"
#include "AllocationService.h"
#include "CommandLineInterface.h"
#include "parsing/LiveRangeParser.h"
#include "WebBuilder.h"
#include "parsing/RegistersParser.h"
#include "OutputWriter.h"
#include <filesystem>
#include <iostream>
#include <map>

using namespace std;
namespace fs = std::filesystem;

namespace {
fs::path resolveOutputPath(const string &path) {
    fs::path requested(path);
    if (requested.has_parent_path()) {
        return requested;
    }
    return fs::path("datasets") / "output" / requested;
}
}

Application::Application() = default;
Application::~Application() = default;

void Application::loadLiveRanges(const string &path) {
    errors_.clear();
    map<string, vector<LiveRange>> fragments;
    LiveRangeParser::parse(path, fragments, errors_);
    if (!errors_.empty()) { return; }
    webs_ = WebBuilder::build(fragments);
    rangesPath_ = path;
    rangesLoaded_ = true;
    allocationAttempted_ = false;
    allocationSucceeded_ = false;
    allocationResult_ = AllocationResult{};
}

void Application::loadRegisters(const string &path) {
    errors_.clear();
    RegistersParser::parse(path, registerConfig_, errors_);
    if (!errors_.empty()) { return; }
    registersPath_ = path;
    registersLoaded_ = true;
    allocationAttempted_ = false;
    allocationSucceeded_ = false;
    allocationResult_ = AllocationResult{};
}

void Application::runAllocation() {
    errors_.clear();
    allocationAttempted_ = true;
    allocationResult_ = AllocationService::allocate(webs_, registerConfig_);
    allocationSucceeded_ = allocationResult_.success;
    errors_ = allocationResult_.messages;

    cout << "Allocation: " << (allocationSucceeded_ ? "success" : "failed") << "\n";
    CommandLineInterface::printErrors(errors_);
}

bool Application::exportResults(const string &path) const {
    if (!allocationAttempted_) {
        cerr << "Please run allocation before exporting results.\n";
        return false;
    }

    fs::path outputPath = resolveOutputPath(path);
    fs::create_directories(outputPath.parent_path());

    if (!OutputWriter::writeToFile(outputPath.string(), webs_, allocationResult_)) {
        cerr << "Could not write output file: " << outputPath.string() << "\n";
        return false;
    }

    cout << "Results exported to " << outputPath.string() << "\n";
    return true;
}

void Application::printResults() const {
    if (!allocationAttempted_) {
        cerr << "Please run allocation before printing results.\n";
        return;
    }

    OutputWriter::write(cout, webs_, allocationResult_);
}

void Application::run() {
    while (true) {
        CommandLineInterface::printMenu(rangesLoaded_,
                                        registersLoaded_,
                                        allocationAttempted_,
                                        allocationSucceeded_,
                                        rangesPath_,
                                        registersPath_,
                                        registerConfig_);
        int choice = CommandLineInterface::readInt("Choice: ", 0, 6);

        switch (choice) {
        case 0:
            cout << "Goodbye.\n";
            return;

        case 1: {
            string path;
            do {
                cout << "Example: ../datasets/provided/ranges/ranges1.txt\n";
                path = CommandLineInterface::readString("Ranges file path: ");
                loadLiveRanges(path);
                CommandLineInterface::printErrors(errors_);
            } while (!errors_.empty());
            cout << "Live ranges loaded successfully.\n";
            break;
        }

        case 2: {
            string path;
            do {
                cout << "Example: ../datasets/provided/registers/registers2.txt\n";
                path = CommandLineInterface::readString("Registers file path: ");
                loadRegisters(path);
                CommandLineInterface::printErrors(errors_);
            } while (!errors_.empty());
            cout << "Registers file loaded successfully.\n";
            break;
        }

        case 3:
            if (!rangesLoaded_) { cout << "Load a ranges file first.\n"; break; }
            CommandLineInterface::printWebs(webs_);
            break;

        case 4:
            if (!rangesLoaded_) { cout << "Load a ranges file first.\n"; break; }
            if (!registersLoaded_) { cout << "Load a registers file first.\n"; break; }
            runAllocation();
            break;

        case 5:
            if (!rangesLoaded_) { cout << "Load a ranges file first.\n"; break; }
            if (!registersLoaded_) { cout << "Load a registers file first.\n"; break; }
            if (!allocationAttempted_) { runAllocation(); }
            printResults();
            break;

        case 6:
            if (!rangesLoaded_) { cout << "Load a ranges file first.\n"; break; }
            if (!registersLoaded_) { cout << "Load a registers file first.\n"; break; }
            if (!allocationAttempted_) { runAllocation(); }
            exportResults(CommandLineInterface::readString("Output file path: "));
            break;
        }
    }
}
