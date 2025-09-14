#include "file_read.h"
#include <fstream>
#include <sstream>
#include <iostream>

FileReader::FileReader(const std::string& filename) : filename(filename) {}

bool FileReader::load() {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Could not open config file: " << filename << "\n";
        return false;
    }

    std::string line, currentSection;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == ';' || line[0] == '#')
            continue;

        if (line.front() == '[' && line.back() == ']') {
            currentSection = line.substr(1, line.size() - 2);
            continue;
        }

        auto pos = line.find('=');
        if (pos != std::string::npos) {
            std::string key = line.substr(0, pos);
            std::string value = line.substr(pos + 1);
            data[currentSection][key] = value;
        }
    }
    return true;
}

std::string FileReader::get(const std::string& section, const std::string& key) const {
    auto sit = data.find(section);
    if (sit != data.end()) {
        auto kit = sit->second.find(key);
        if (kit != sit->second.end()) {
            return kit->second;
        }
    }
    return {};
}
