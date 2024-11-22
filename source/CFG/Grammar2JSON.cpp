//
// Created by joachimverleysen on 11/21/24.
//
#include "Grammar2JSON.h"

FilePath Grammar2JSON::convert(std::string& inputfile) {
fs::path json_path = "input/CFG/config/__CONFIG__.json";

        std::ofstream json_out(json_path);
        if (json_out.is_open()) {
            json_out << "Hello, World";
        }

        FileReader reader{inputfile};
        reader.readFile();
        std::string content = reader.getContent();
        nlohmann::json j;
        std::istringstream stream(content);
        std::string line;

        size_t pos = 0;
        int lineNr=0;

        while (std::getline(stream, line)) {
            std::string production;
            size_t arrowPos = line.find("=>");
            if (arrowPos != std::string::npos) {
                while ()
            }
                processProduction(json_out, lineNr);

            lineNr++;

        }

        return FilePath{};
}

void Grammar2JSON::processProduction(std::ofstream &json_out, int lineNr) {

}