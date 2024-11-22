//
// Created by joachimverleysen on 11/21/24.
//
#include "Grammar2JSON.h"

FilePath Grammar2JSON::convert(std::string &content, std::ofstream &json_out) {
        std::istringstream stream(content);
        std::string line;

        size_t pos = 0;
        int lineCount=0;
        std::string production;

        while (std::getline(stream, line)) {
            if (lineCount++ == 0 && line.find("=>") == std::string::npos) {
                throw std::string("Syntax error in inputfile: Did not find '=>'");
            }
            if (!line.empty()) {
                production += line;
            }
            else {
                processProduction(json_out, production);
                production.clear();
                lineCount = 0;
            }
            size_t arrowPos = line.find("=>");
            if (arrowPos != std::string::npos) {

            }


        }

        return FilePath{};
}

void Grammar2JSON::processProduction(std::ofstream &json_out, std::string &production) {

}