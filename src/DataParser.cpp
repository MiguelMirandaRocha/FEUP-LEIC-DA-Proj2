#include "DataParser.h"
#include <fstream>
#include <sstream>
#include <map>
#include <algorithm>

using namespace std;

string DataParser::trim(const string &s) {
    size_t left = s.find_first_not_of(" \t\r\n");

    if (left == string::npos) {
        return "";
    }

    size_t right = s.find_last_not_of(" \t\r\n");
    return s.substr(left, right - left + 1);
}

vector<string> DataParser::splitCSV(const string &s) {
    vector<string> result;
    stringstream ss(s);
    string token;

    while (getline(ss, token, ',')) {
        string trimmedToken = trim(token);
        if (!trimmedToken.empty()) {
            result.push_back(trimmedToken);
        }
    }
    return result;
}

vector<Web> DataParser::createWebsFromRanges(const string& varName, vector<LiveRange>& sortedRanges) {
    vector<Web> varWebs;
    if (sortedRanges.empty()) return varWebs;

    Web currentWeb;
    currentWeb.varName = varName;
    currentWeb.ranges.push_back(sortedRanges[0]);

    for (size_t i = 1; i < sortedRanges.size(); ++i) {
        if (sortedRanges[i].start == currentWeb.ranges.back().end) {
            currentWeb.ranges.push_back(sortedRanges[i]);
        } else {
            varWebs.push_back(currentWeb);
            currentWeb = Web();
            currentWeb.varName = varName;
            currentWeb.ranges.push_back(sortedRanges[i]);
        }
    }
    varWebs.push_back(currentWeb);
    return varWebs;
}

vector<Web> DataParser::buildWebs(map<string, vector<LiveRange>> &perVar) {
    vector<Web> allWebs;
    int nextId = 0;

    for (auto &[varName, ranges] : perVar) {
        sort(ranges.begin(), ranges.end(), [](const LiveRange &a, const LiveRange &b) {
            return a.start < b.start;
        });

        auto websForVar = createWebsFromRanges(varName, ranges);

        for (auto &w : websForVar) {
            w.id = nextId++;
            allWebs.push_back(w);
        }
    }
    return allWebs;
}

void DataParser::extractRangesFromTokens(const vector<string>& tokens, int lineNo, vector<LiveRange>& targetRanges, vector<string>& errors, LiveRange& cur, bool& inRange) {
    for (const auto &tok : tokens) {
        if (tok.empty()) continue;
        char suffix = tok.back();

        if (suffix == '+') {
            if (inRange) {
                errors.push_back("Line " + to_string(lineNo) + ": unexpected '+' before range closed");
            }
            cur = LiveRange();
            try {
                cur.start = stoi(tok.substr(0, tok.size() - 1));
            } catch (...) {
                errors.push_back("Line " + to_string(lineNo) + ": invalid number format");
                continue;
            }
            inRange = true;
            
        } else if (suffix == '-') {
            if (!inRange) {
                errors.push_back("Line " + to_string(lineNo) + ": '-' without preceding '+'");
                continue;
            }
            try {
                cur.end = stoi(tok.substr(0, tok.size() - 1));
            } catch (...) {
                errors.push_back("Line " + to_string(lineNo) + ": invalid number format");
                continue;
            }
            targetRanges.push_back(cur);
            inRange = false;
            
        } else {
            if (!inRange) {
                errors.push_back("Line " + to_string(lineNo) + ": midpoint without open range");
                continue;
            }
            try {
                cur.midpoints.push_back(stoi(tok));
            } catch (...) {
                errors.push_back("Line " + to_string(lineNo) + ": invalid number format");
                continue;
            }
        }
    }
}


void DataParser::parseLine(const string& line, int lineNo, map<string, vector<LiveRange>>& perVar, map<string, LiveRange>& activeRanges, 
    map<string, bool>& inRangeFlags, vector<string>& errors) {
                           
    string trimmedLine = trim(line);
    if (trimmedLine.empty() || trimmedLine[0] == '#') return;

    auto colon = trimmedLine.find(':');
    if (colon == string::npos) {
        errors.push_back("Line " + to_string(lineNo) + ": missing ':' separator");
        return;
    }

    string varName = trim(trimmedLine.substr(0, colon));
    string pointsStr = trim(trimmedLine.substr(colon + 1));

    if (varName.empty()) {
        errors.push_back("Line " + to_string(lineNo) + ": empty variable name");
        return;
    }

    auto tokens = splitCSV(pointsStr);
    extractRangesFromTokens(tokens, lineNo, perVar[varName], errors, activeRanges[varName], inRangeFlags[varName]);
}



bool DataParser::parseLiveRangesFile(const string &path, vector<Web> &out, vector<string> &errors) {
    ifstream f(path);
    if (!f.is_open()) {
        errors.push_back("Cannot open file: " + path);
        return false;
    }

    map<string, vector<LiveRange>> perVar;
    map<string, LiveRange> activeRanges;
    map<string, bool> inRangeFlags;
    
    string line;
    int lineNo = 0;

    while (getline(f, line)) {
        ++lineNo;
        parseLine(line, lineNo, perVar, activeRanges, inRangeFlags, errors);
    }

    for (const auto& [varName, inRange] : inRangeFlags) {
        if (inRange) {
            errors.push_back("Variable " + varName + ": range opened but never closed at end of file");
        }
    }

    if (perVar.empty()) {
        errors.push_back("No valid live ranges found in file");
        return false;
    }

    out = buildWebs(perVar);
    return errors.empty();
}