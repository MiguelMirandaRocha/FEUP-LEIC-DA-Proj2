#include "LRParser.h"
#include <fstream>
#include <sstream>

using namespace std;

string LRParser::trim(const string &s) {
    size_t left = s.find_first_not_of(" \t\r\n");

    if (left == string::npos) {
        return "";
    }

    size_t right = s.find_last_not_of(" \t\r\n");
    return s.substr(left, right - left + 1);
}

vector<string> LRParser::splitCSV(const string &s) {
    vector<string> result;
    stringstream ss(s);
    string token;

    while (getline(ss, token, ',')) {
        string t = trim(token);

        if (!t.empty()) {
            result.push_back(t);
        }
    }
    return result;
}

void LRParser::extractRangesFromTokens(const vector<string> &tokens, int lineNo, vector<LiveRange> &targetRanges, vector<string> &errors) {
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



void LRParser::parseLine(const string &line, int lineNo, map<string, vector<LiveRange>> &perVar, vector<string> &errors) {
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

    if (tokens.empty()) {
        errors.push_back("Line " + to_string(lineNo) + ": no valid points found for variable '" + varName + "'");
        return;
    }
    
    extractRangesFromTokens(tokens, lineNo, perVar[varName], errors);
}

bool LRParser::parse(const string &path, map<string, vector<LiveRange>> &out, vector<string> &errors) {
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
