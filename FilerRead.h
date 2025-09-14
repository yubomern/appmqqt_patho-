#ifndef FILE_READ_H
#define FILE_READ_H

#include <string>
#include <unordered_map>

class FileReader {
public:
    explicit FileReader(const std::string& filename);
    std::string get(const std::string& section, const std::string& key);

private:
    std::unordered_map<std::string, std::unordered_map<std::string, std::string>> data;
    void parseFile(const std::string& filename);
};

#endif
