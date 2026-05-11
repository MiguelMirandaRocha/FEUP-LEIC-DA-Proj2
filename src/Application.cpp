#include "Application.h"
#include "AllocationService.h"
#include "CommandLineInterface.h"
#include "LiveRangeParser.h"
#include "WebBuilder.h"
#include "RegistersParser.h"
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
    rangesLoaded_ = true;
    allocationAttempted_ = false;
    allocationSucceeded_ = false;
    allocationResult_ = AllocationResult{};
}

void Application::loadRegisters(const string &path) {
    errors_.clear();
    RegistersParser::parse(path, registerConfig_, errors_);
    if (!errors_.empty()) { return; }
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
        cerr << "Run allocation before exporting results.\n";
        return false;
    }

    fs::path outputPath = resolveOutputPath(path);
    fs::create_directories(outputPath.parent_path());

    if (!OutputWriter::writeToFile(outputPath.string(), webs_, allocationResult_)) {
        cerr << "Cannot write output file: " << outputPath.string() << "\n";
        return false;
    }

    return true;
}

void Application::printResults() const {
    if (!allocationAttempted_) {
        cerr << "Run allocation before printing results.\n";
        return;
    }

    OutputWriter::write(cout, webs_, allocationResult_);
}

void Application::run() {
    while (true) {
        CommandLineInterface::printMenu();
        int choice = CommandLineInterface::readInt("Choice: ", 0, 5);

        switch (choice) {
        case 0:
            cout << "Goodbye.\n";
            return;

        case 1: {
            string path;
            do {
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
            if (!allocationAttempted_) { break; }
            exportResults(CommandLineInterface::readString("Output file path: "));
            break;
        }
    }
}
