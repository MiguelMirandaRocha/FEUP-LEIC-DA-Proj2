#include "RegistersParser.h"
#include "StringUtils.h"
#include <fstream>

using namespace std;

bool RegistersParser::parse(const string &path, int &numRegisters, string &algorithm, int &algoParam, vector<string> &errors) {
    ifstream f(path);
    if (!f.is_open()) {
        errors.push_back("Cannot open file: " + path);
        return false;
    }

    numRegisters = -1;
    algorithm = "";
    algoParam = -1;

    string line;
    int lineNo = 0;

    while (getline(f, line)) {
        ++lineNo;
        string trimmed = StringUtils::trim(line);
        if (trimmed.empty() || trimmed[0] == '#') continue;

        string key, valueStr;
        if (!StringUtils::splitAtColon(trimmed, key, valueStr)) {
            errors.push_back("Line " + to_string(lineNo) + ": missing ':' separator");
            continue;
        }

        if (key == "registers") {
            try {
                numRegisters = stoi(valueStr);
            } 
            catch (...) {
                errors.push_back("Line " + to_string(lineNo) + ": invalid register count '" + valueStr + "'");
            }
        } 
        else if (key == "algorithm") {
            auto commaPos = valueStr.find(',');
            if (commaPos != string::npos) {
                algorithm = StringUtils::trim(valueStr.substr(0, commaPos));
                string paramStr = StringUtils::trim(valueStr.substr(commaPos + 1));

                try {
                    algoParam = stoi(paramStr);
                } 
                catch (...) {
                    errors.push_back("Line " + to_string(lineNo) + ": invalid algorithm parameter '" + paramStr + "'");
                }
            } 
            else {
                algorithm = valueStr;
            }
        } 
        else {
            errors.push_back("Line " + to_string(lineNo) + ": unknown configuration key '" + key + "'");
        }
    }

    if (numRegisters == -1) {
        errors.push_back("Error: 'registers' count not found in file");
        return false;
    }
    
    if (algorithm.empty()) {
        errors.push_back("Error: 'algorithm' type not found in file");
        return false;
    }

    return true;
}