//
// Created by joachimverleysen on 11/8/24.
//

#ifndef MB_PROJECT_FILEREADER_H
#define MB_PROJECT_FILEREADER_H


#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

class FileReader {
private:
    std::string filename;   // Het pad naar het bestand
    std::string content;    // De inhoud van het bestand

public:
    // Constructor: stelt het pad naar het bestand in
    FileReader(const std::string& file) : filename(file) {}

    // Leest het bestand in en slaat de inhoud op in de content string
    bool readFile() {
        std::ifstream fileStream(filename);  // Open het bestand voor lezen

        if (!fileStream.is_open()) {
            std::cerr << "Fout bij openen van bestand: " << filename << std::endl;
            return false;
        }

        std::ostringstream oss;  // Stringstream om bestand inhoud in op te slaan
        oss << fileStream.rdbuf();  // Lees de hele inhoud van het bestand

        content = oss.str();  // Zet de inhoud om naar een string
        return true;
    }

    // Geeft de inhoud van het bestand terug
    std::string getContent() const {
        return content;
    }

    // Geeft de naam van het bestand terug
    std::string getFilename() const {
        return filename;
    }
};


#endif //MB_PROJECT_FILEREADER_H
