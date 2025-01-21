//
// Created by joachimverleysen on 11/8/24.
//

#ifndef MB_PROJECT_FILEREADER_H
#define MB_PROJECT_FILEREADER_H


#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <utility>

class FileReader {
private:
    std::string filename;
    std::string content;

public:
    explicit FileReader(std::string  file) : filename(std::move(file)) {}

    bool readFile() {
        std::ifstream fileStream(filename);

        if (!fileStream.is_open()) {
            std::cerr << "Couldn't open file: " << filename << std::endl;
            return false;
        }

        std::ostringstream oss;
        oss << fileStream.rdbuf();

        content = oss.str();
        return true;
    }

    [[nodiscard]] std::string getContent() const {
        return content;
    }

};


#endif //MB_PROJECT_FILEREADER_H
