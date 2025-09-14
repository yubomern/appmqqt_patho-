#include "file_read.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <stdexcept>
#include <iostream>

FileReader::FileReader(const std::string& filename) {
    parseFile(filename);
}

void FileReader::parseFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open config file: " + filename);
    }

    std::string line, currentSection;
    while (std::getline(file, line)) {
        // Remove whitespace
        line.erase(std::remove_if(line.begin(), line.end(), ::isspace), line.end());

        if (line.empty() || line[0] == '#') continue;

        if (line.front() == '[' && line.back() == ']') {
            currentSection = line.substr(1, line.size() - 2);
        } else {
            size_t pos = line.find('=');
            if (pos != std::string::npos && !currentSection.empty()) {
                std::string key = line.substr(0, pos);
                std::string value = line.substr(pos + 1);
                data[currentSection][key] = value;
            }
        }
    }
}

std::string FileReader::get(const std::string& section, const std::string& key) {
    if (data.count(section) && data[section].count(key)) {
        return data[section][key];
    }
    throw std::runtime_error("Missing key: [" + section + "] " + key);
}
