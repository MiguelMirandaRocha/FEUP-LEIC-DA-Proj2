#include "parsing/RegistersParser.h"
#include "StringUtils.h"
#include <fstream>

using namespace std;

bool RegistersParser::parse(const string &path, RegisterConfig &config, vector<string> &errors) {
    ifstream f(path);
    if (!f.is_open()) {
        errors.push_back("Could not open registers file: " + path);
        return false;
    }

    config = RegisterConfig{};
    string algorithmName;

    string line;
    int lineNo = 0;

    while (getline(f, line)) {
        ++lineNo;
        string trimmed = StringUtils::trim(line);
        if (trimmed.empty() || trimmed[0] == '#') continue;

        string key, valueStr;
        if (!StringUtils::splitAtColon(trimmed, key, valueStr)) {
            errors.push_back("Line " + to_string(lineNo) + ": expected ':' between the key and value");
            continue;
        }

        if (key == "registers") {
            try {
                config.registerCount = stoi(valueStr);
            } 
            catch (...) {
                errors.push_back("Line " + to_string(lineNo) + ": invalid register count '" + valueStr + "'");
            }
        } 
        else if (key == "algorithm") {
            auto commaPos = valueStr.find(',');
            if (commaPos != string::npos) {
                algorithmName = StringUtils::trim(valueStr.substr(0, commaPos));
                string paramStr = StringUtils::trim(valueStr.substr(commaPos + 1));

                try {
                    config.parameter = stoi(paramStr);
                } 
                catch (...) {
                    errors.push_back("Line " + to_string(lineNo) + ": invalid algorithm parameter '" + paramStr + "'");
                }
            } 
            else {
                algorithmName = valueStr;
            }
        } 
        else {
            errors.push_back("Line " + to_string(lineNo) + ": unknown setting '" + key + "'");
        }
    }

    config.algorithm = parseAlgorithmType(algorithmName);

    if (config.registerCount <= 0) {
        errors.push_back("Missing or invalid 'registers' value");
        return false;
    }
    
    if (algorithmName.empty()) {
        errors.push_back("Missing 'algorithm' value");
        return false;
    }

    if (config.algorithm == AlgorithmType::Unknown) {
        errors.push_back("Unknown algorithm '" + algorithmName + "'");
        return false;
    }

    return true;
}
