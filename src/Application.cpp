#include "Application.h"
#include "CommandLineInterface.h"
#include "LiveRangeParser.h"
#include "WebBuilder.h"
#include "RegistersParser.h"
#include "InterferenceBuilder.h"
#include "BasicGraphColoring.h"
#include "FreeGraphColoring.h"
#include "OutputWriter.h"
#include "SpillingGraphColoring.h"
#include "SplittingGraphColoring.h"
#include <iostream>
#include <map>
#include <set>

using namespace std;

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
}

void Application::loadRegisters(const string &path) {
    errors_.clear();
    int parsedRegisterCount;
    string parsedAlgorithm;
    int parsedAlgorithmParameter;
    RegistersParser::parse(path, parsedRegisterCount, parsedAlgorithm, parsedAlgorithmParameter, errors_);
    if (!errors_.empty()) { return; }
    registerCount_ = parsedRegisterCount;
    algorithm_ = parsedAlgorithm;
    algorithmParameter_ = parsedAlgorithmParameter;
    registersLoaded_ = true;
    allocationAttempted_ = false;
    allocationSucceeded_ = false;
}

void Application::runAllocation() {
    errors_.clear();
    allocationAttempted_ = true;
    allocationSucceeded_ = false;
    for (auto &web : webs_) {
        web.color = -1;
    }

    Graph<int> graph = InterferenceBuilder::build(webs_);
    map<int, int> allocation;

    if (algorithm_ == "basic") {
        allocationSucceeded_ = BasicGraphColoring::basicColoring(graph, registerCount_, allocation, errors_);
    } else if (algorithm_ == "spilling") {
        if (algorithmParameter_ < 0) {
            errors_.push_back("Error: spilling requires a numeric parameter.");
        } else {
            set<int> spilled;
            allocationSucceeded_ = SpillingGraphColoring::colorWithSpilling(graph, registerCount_, algorithmParameter_, allocation, spilled, errors_);
        }
    } else if (algorithm_ == "splitting") {
        if (algorithmParameter_ < 0) {
            errors_.push_back("Error: splitting requires a numeric parameter.");
        } else {
            allocationSucceeded_ = SplittingGraphColoring::colorWithSplitting(webs_, registerCount_, algorithmParameter_, allocation, errors_);
        }
    } else if (algorithm_ == "free") {
        allocationSucceeded_ = FreeGraphColoring::color(graph, registerCount_, allocation, errors_);
    } else {
        errors_.push_back("Error: unknown algorithm '" + algorithm_ + "'.");
    }

    if (allocationSucceeded_) {
        for (auto &web : webs_) {
            auto it = allocation.find(web.id);
            if (it != allocation.end()) {
                web.color = it->second;
            }
        }
    } else {
        errors_.push_back("Warning: assignment to the provided number of registers was not possible.");
    }

    cout << "Allocation: " << (allocationSucceeded_ ? "success" : "failed") << "\n";
    CommandLineInterface::printErrors(errors_);
}

bool Application::exportResults(const string &path) const {
    if (!allocationAttempted_) {
        cerr << "Run allocation before exporting results.\n";
        return false;
    }

    if (!OutputWriter::writeToFile(path, webs_, allocationSucceeded_)) {
        cerr << "Cannot write output file: " << path << "\n";
        return false;
    }

    return true;
}

void Application::printResults() const {
    if (!allocationAttempted_) {
        cerr << "Run allocation before printing results.\n";
        return;
    }

    OutputWriter::write(cout, webs_, allocationSucceeded_);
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
