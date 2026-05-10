#include "StringUtils.h"
#include <sstream>

using namespace std;

string StringUtils::trim(const string &s) {
    size_t left = s.find_first_not_of(" \t\r\n");
    
    if (left == string::npos) {
        return "";
    }
    
    size_t right = s.find_last_not_of(" \t\r\n");
    return s.substr(left, right - left + 1);
}

vector<string> StringUtils::splitCSV(const string &s) {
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

bool StringUtils::splitAtColon(const string &line, string &left, string &right) {
    auto colon = line.find(':');
    if (colon == string::npos) {
        return false;
    }
    
    left = trim(line.substr(0, colon));
    right = trim(line.substr(colon + 1));
    
    return true;
}