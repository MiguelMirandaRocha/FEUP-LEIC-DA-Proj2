#include "Application.h"
#include "CommandLineInterface.h"
#include "LiveRangeParser.h"
#include "WebBuilder.h"
#include "RegistersParser.h"
#include "InterferenceBuilder.h"
#include "BasicGraphColoring.h"
#include <iostream>
#include <map>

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
    int K; string algo; int algoParam;
    RegistersParser::parse(path, K, algo, algoParam, errors_);
    if (!errors_.empty()) { return; }
    lastK_ = K;
    lastAlgo_ = algo;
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

    if (lastAlgo_ != "basic") {
        cout << "Algorithm '" << lastAlgo_ << "' is not yet implemented.\n";
        return;
    }

    Graph<int> graph = InterferenceBuilder::build(webs_);
    map<int, int> allocation;
    allocationSucceeded_ = BasicGraphColoring::basicColoring(graph, lastK_, allocation, errors_);

    if (allocationSucceeded_) {
        for (auto &web : webs_) {
            auto it = allocation.find(web.id);
            if (it != allocation.end()) {
                web.color = it->second;
            }
        }
    }

    cout << "Allocation: " << (allocationSucceeded_ ? "success" : "failed") << "\n";
    CommandLineInterface::printErrors(errors_);
}

bool Application::exportResults(const string &) const {
    return false;
}

void Application::printResults() const {}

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
            cout << "Not yet implemented.\n";
            break;
        }
    }
}
