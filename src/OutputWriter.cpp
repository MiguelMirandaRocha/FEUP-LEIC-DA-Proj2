#include "OutputWriter.h"
#include <algorithm>
#include <fstream>
#include <ostream>
#include <set>
#include <sstream>

using namespace std;

namespace {
struct ProgramPoint {
    int line;
    char suffix;
};

int suffixRank(char suffix) {
    if (suffix == '+') return 0;
    if (suffix == '-') return 2;
    return 1;
}

bool operator<(const ProgramPoint &a, const ProgramPoint &b) {
    if (a.line != b.line) return a.line < b.line;
    return suffixRank(a.suffix) < suffixRank(b.suffix);
}
}

bool OutputWriter::writeToFile(const string &path, const vector<Web> &webs, const AllocationResult &result) {
    ofstream file(path);
    if (!file.is_open()) {
        return false;
    }

    write(file, webs, result);
    return true;
}

void OutputWriter::write(ostream &out, const vector<Web> &webs, const AllocationResult &result) {
    writeWebs(out, webs);
    writeAllocation(out, webs, result);
}

void OutputWriter::writeWebs(ostream &out, const vector<Web> &webs) {
    out << "webs: " << webs.size() << '\n';
    for (const auto &web : webs) {
        out << "web" << web.id << ": " << formatWeb(web) << '\n';
    }
}

void OutputWriter::writeAllocation(ostream &out, const vector<Web> &webs, const AllocationResult &result) {
    set<int> registersUsed;
    for (const auto &[webId, color] : result.registerAssignments) {
        if (color >= 0) {
            registersUsed.insert(color);
        }
    }

    out << "registers: " << registersUsed.size() << '\n';

    vector<Web> sortedWebs = webs;
    sort(sortedWebs.begin(), sortedWebs.end(), [](const Web &a, const Web &b) {
        if (a.color != b.color) return a.color < b.color;
        return a.id < b.id;
    });

    for (const auto &web : sortedWebs) {
        auto registerIt = result.registerAssignments.find(web.id);
        if (result.memoryWebs.count(web.id) || registerIt == result.registerAssignments.end()) {
            out << "M: web" << web.id << '\n';
        } else {
            out << "r" << registerIt->second << ": web" << web.id << '\n';
        }
    }
}

string OutputWriter::formatWeb(const Web &web) {
    set<ProgramPoint> points;

    for (const auto &range : web.ranges) {
        if (range.start != -1) {
            points.insert({range.start, '+'});
        }
        for (int midpoint : range.midpoints) {
            points.insert({midpoint, '\0'});
        }
        for (int end : range.ends) {
            points.insert({end, '-'});
        }
    }

    ostringstream out;
    bool first = true;
    for (const auto &point : points) {
        if (!first) {
            out << ',';
        }
        first = false;
        out << point.line;
        if (point.suffix != '\0') {
            out << point.suffix;
        }
    }

    return out.str();
}
