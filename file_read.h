#ifndef FILE_READ_H
#define FILE_READ_H

#include <string>
#include <map>

class FileReader {
public:
    explicit FileReader(const std::string& filename);
    bool load();

    std::string get(const std::string& section, const std::string& key) const;

private:
    std::string filename;
    std::map<std::string, std::map<std::string, std::string>> data;
};

#endif
