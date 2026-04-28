#include "LiveRangeParser.h"
#include "StringUtils.h"
#include <fstream>
#include <sstream>

using namespace std;

void LiveRangeParser::extractRangesFromTokens(const vector<string> &tokens, int lineNo, vector<LiveRange> &targetRanges, vector<string> &errors) {
    LiveRange fragment;

    for (const auto &tok : tokens) {
        char suffix = tok.back();
        try {
            if (suffix == '+') {
                if (fragment.start != -1)
                    errors.push_back("Line " + to_string(lineNo) + ": multiple '+' in one entry for token '" + tok + "'");
                fragment.start = stoi(tok.substr(0, tok.size() - 1));
            } 

            else if (suffix == '-') {
                int val = stoi(tok.substr(0, tok.size() - 1));
                if (fragment.end != -1) fragment.midpoints.push_back(fragment.end);
                fragment.end = val;
            } 

            else {
                fragment.midpoints.push_back(stoi(tok));
            }
        } catch (...) {
            errors.push_back("Line " + to_string(lineNo) + ": invalid number format '" + tok + "'");
        }
    }

    if (fragment.start != -1 || fragment.end != -1 || !fragment.midpoints.empty())
        targetRanges.push_back(fragment);
}



void LiveRangeParser::parseLine(const string &line, int lineNo, map<string, vector<LiveRange>> &perVar, vector<string> &errors) {
    string trimmedLine = StringUtils::trim(line);
    if (trimmedLine.empty() || trimmedLine[0] == '#') return;

    string varName, pointsStr;
    if (!StringUtils::splitAtColon(trimmedLine, varName, pointsStr)) {
        errors.push_back("Line " + to_string(lineNo) + ": missing ':' separator");
        return;
    }

    if (varName.empty()) {
        errors.push_back("Line " + to_string(lineNo) + ": empty variable name");
        return;
    }

    auto tokens = StringUtils::splitCSV(pointsStr);
    if (tokens.empty()) {
        errors.push_back("Line " + to_string(lineNo) + ": no valid points found for variable '" + varName + "'");
        return;
    }
    
    extractRangesFromTokens(tokens, lineNo, perVar[varName], errors);
}

bool LiveRangeParser::parse(const string &path, map<string, vector<LiveRange>> &out, vector<string> &errors) {
    ifstream f(path);
    if (!f.is_open()) {
        errors.push_back("Cannot open file: " + path);
        return false;
    }

    string line;
    int lineNo = 0;
    while (getline(f, line)) {
        ++lineNo;
        parseLine(line, lineNo, out, errors);
    }

    if (out.empty()) {
        errors.push_back("No valid live ranges found in file");
        return false;
    }

    return true;
}