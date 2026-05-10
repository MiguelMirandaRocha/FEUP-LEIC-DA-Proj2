#include "CommandLineInterface.h"
#include <iostream>
#include <limits>
#include "StringUtils.h"

using namespace std;

int CommandLineInterface::readInt(const string &prompt, int min, int max) {
    int v;
    while (true) {
        cout << prompt;
        if (cin >> v && v >= min && v <= max) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return v;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Not a valid option. Please select one of the above.\n";
    }
}

string CommandLineInterface::readString(const string &prompt) {
    string s;
    while (true) {
        cout << prompt;
        getline(cin, s);
        s = StringUtils::trim(s);
        if (!s.empty()) return s;
        cout << "Input cannot be empty.\n";
    }
}

void CommandLineInterface::printMenu() {
    cout << "\n=== Register Allocator ===\n"
              << "1. Provide ranges file\n"
              << "2. Provide registers file\n"
              << "3. View webs\n"
              << "4. Print results\n"
              << "5. Export results\n"
              << "0. Exit\n";
}

void CommandLineInterface::printErrors(const vector<string> &errors) {
    if (errors.empty()) return;
    cout << "Warnings (" << errors.size() << "):\n";
    for (const auto &e : errors)
        cout << "  ! " << e << "\n";
}

void CommandLineInterface::printWebs(const vector<Web> &webs) {
    cout << "\n-- Webs (" << webs.size() << ") --\n";
    for (const auto &w : webs) {
        cout << "  Web " << w.id << " [" << w.varName << "] "
                  << "degree=" << w.degree << " color=";
        if (w.color == -1) cout << "unassigned";
        else               cout << "r" << w.color;
        cout << "  ranges: ";
        for (const auto &r : w.ranges) {
            cout << r.start << "+";
            for (int m : r.midpoints) cout << "," << m;
            for (int e : r.ends)      cout << "," << e << "-";
            cout << "  ";
        }
        cout << "\n";
    }
}

